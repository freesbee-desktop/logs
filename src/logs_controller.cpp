#include "logs_controller.h"
#include "log_parsers.h"

#include <QClipboard>
#include <QDesktopServices>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QSaveFile>
#include <QUrl>
#include <QtConcurrent/QtConcurrentRun>

using namespace freesbee::logs;

LogsController::LogsController(std::unique_ptr<LogBackend> backend,
                               bool startDark,
                               const QString &initialCategory,
                               const QString &initialFile,
                               QObject *parent)
    : QObject(parent)
    , m_backend(std::move(backend))
    , m_startDark(startDark)
    , m_activeCategory(initialCategory)
{
    m_liveTimer.setInterval(2000);
    connect(&m_liveTimer, &QTimer::timeout, this, &LogsController::refresh);
    connect(&m_loader, &QFutureWatcher<Loaded>::finished, this, [this] {
        apply(m_loader.result(), false);
        if (m_refreshAgain) {
            m_refreshAgain = false;
            refresh();
        }
    });

    // The first load happens here, so the window opens with its entries.
    apply(load(m_backend.get(), QString()), true);

    if (!initialFile.isEmpty())
        openCustomFile(initialFile);
}

LogsController::~LogsController()
{
    // The loader uses the backend: let it finish before that goes.
    m_loader.waitForFinished();
}

QString LogsController::appVersion() const
{
    return QStringLiteral(LOGS_VERSION);
}

void LogsController::setActiveCategory(const QString &cat)
{
    if (m_activeCategory == cat)
        return;
    m_activeCategory = cat;
    m_selectedEntryId = -1;
    rebuildFiltered();
}

void LogsController::setSeverityFilter(const QString &sev)
{
    const QString norm = (sev == QStringLiteral("error") || sev == QStringLiteral("warning") || sev == QStringLiteral("info"))
        ? sev
        : QStringLiteral("all");
    if (m_severityFilter == norm)
        return;
    m_severityFilter = norm;
    rebuildFiltered();
}

void LogsController::setSearchQuery(const QString &q)
{
    if (m_searchQuery == q)
        return;
    m_searchQuery = q;
    rebuildFiltered();
}

void LogsController::setLiveMode(bool on)
{
    if (m_liveMode == on)
        return;
    m_liveMode = on;
    if (m_liveMode)
        m_liveTimer.start();
    else
        m_liveTimer.stop();
    emit liveModeChanged();
}

QString LogsController::activeCategoryTitle() const
{
    if (m_activeCategory == QStringLiteral("important"))
        return tr("Important");
    if (m_activeCategory == QStringLiteral("system"))
        return tr("System (/var/log/messages)");
    if (m_activeCategory == QStringLiteral("kernel"))
        return tr("Kernel (dmesg)");
    if (m_activeCategory == QStringLiteral("desktop"))
        return tr("Desktop (Freesbee)");
    if (m_activeCategory == QStringLiteral("auth"))
        return tr("Security & Auth");
    if (m_activeCategory == QStringLiteral("services"))
        return tr("Services & Cron");
    if (m_activeCategory == QStringLiteral("file"))
        return m_customFileName.isEmpty() ? tr("Opened File") : m_customFileName;
    return tr("Logs");
}

bool LogsController::authRestricted() const
{
    return m_snapshot.sources.value(QStringLiteral("auth")).permissionDenied;
}

bool LogsController::activeCategoryRestricted() const
{
    if (m_activeCategory == QStringLiteral("important") || m_activeCategory == QStringLiteral("file"))
        return false;
    return m_snapshot.sources.value(m_activeCategory).permissionDenied;
}

QString LogsController::activeCategoryRestrictionNote() const
{
    return m_snapshot.sources.value(m_activeCategory).restrictionNote;
}

QVector<LogEntry> LogsController::loadCustom(const QString &path)
{
    QVector<LogEntry> entries = parseSyslogLines(readTailUtf8(path, kMaxLogReadBytes, true),
                                                 QStringLiteral("file"), path);
    finalizeEntries(entries, QDateTime::currentDateTime());
    return entries;
}

// Runs on a worker thread: the reads (several MiB, and dmesg) and the
// parsing would otherwise stall the window every two seconds in Live mode.
LogsController::Loaded LogsController::load(LogBackend *backend, const QString &customPath)
{
    Loaded loaded;
    loaded.snapshot = backend->query();
    finalizeEntries(loaded.snapshot.entries, QDateTime::currentDateTime());
    loaded.customPath = customPath;
    if (!customPath.isEmpty())
        loaded.customEntries = loadCustom(customPath);
    return loaded;
}

void LogsController::refresh()
{
    if (!m_backend)
        return;
    if (m_loader.isRunning()) {
        m_refreshAgain = true;
        return;
    }
    m_loader.setFuture(QtConcurrent::run(&LogsController::load, m_backend.get(), m_customFilePath));
}

static bool sameEntries(const QVector<LogEntry> &a, const QVector<LogEntry> &b)
{
    if (a.size() != b.size())
        return false;
    for (qsizetype i = 0; i < a.size(); ++i) {
        if (a[i].id != b[i].id)
            return false;
    }
    return true;
}

void LogsController::apply(Loaded &&loaded, bool force)
{
    // A file opened or closed while this was loading: its entries are stale.
    const bool customCurrent = loaded.customPath == m_customFilePath;
    const bool unchanged = sameEntries(loaded.snapshot.entries, m_snapshot.entries)
        && loaded.snapshot.sources == m_snapshot.sources
        && loaded.snapshot.osRelease == m_snapshot.osRelease
        && (!customCurrent || sameEntries(loaded.customEntries, m_customEntries));
    // Nothing new: leave the list alone, so it keeps its place and selection.
    if (unchanged && !force)
        return;

    if (!force)
        emit entriesAboutToRefresh();
    m_snapshot = std::move(loaded.snapshot);
    if (customCurrent)
        m_customEntries = std::move(loaded.customEntries);

    recountCategories();
    emit snapshotChanged();
    rebuildFiltered();
}

int LogsController::indexOfEntry(double id) const
{
    const qint64 key = qint64(id);
    for (qsizetype i = 0; i < m_filteredEntries.size(); ++i) {
        if (m_filteredEntries[i].id == key)
            return int(i);
    }
    return -1;
}

void LogsController::selectEntry(double value)
{
    const qint64 id = qint64(value);
    if (m_selectedEntryId == id)
        return;
    m_selectedEntryId = id;
    updateSelectionMap();
}

void LogsController::copySelectedEntry()
{
    const QString raw = m_selectedEntryMap.value(QStringLiteral("rawLine")).toString();
    if (raw.isEmpty())
        return;
    if (QClipboard *cb = QGuiApplication::clipboard()) {
        cb->setText(raw);
        setStatus(tr("Copied log entry to clipboard."));
    }
}

void LogsController::exportFiltered(const QString &path)
{
    QString local = path.trimmed();
    if (local.startsWith(QStringLiteral("file://")))
        local = QUrl(local).toLocalFile();

    if (!isSafeExportPath(local)) {
        setStatus(tr("Cannot export to this path."));
        return;
    }

    QSaveFile out(local);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Text)) {
        setStatus(tr("Could not write export file."));
        return;
    }

    for (const LogEntry &e : m_filteredEntries) {
        out.write(e.rawLine.toUtf8());
        out.write("\n");
    }

    if (!out.commit()) {
        setStatus(tr("Could not save export file."));
        return;
    }
    QFile::setPermissions(local, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    setStatus(tr("Exported %1 entries to %2.").arg(m_filteredEntries.size()).arg(sanitizeText(QFileInfo(local).fileName(), 80)));
}

void LogsController::openCustomFile(const QString &pathOrUrl)
{
    QString local = pathOrUrl.trimmed();
    if (local.startsWith(QStringLiteral("file://"))) {
        const QUrl u(local);
        if (!u.isLocalFile()) {
            setStatus(tr("Only local log files can be opened."));
            return;
        }
        local = u.toLocalFile();
    }

    if (!isSafeLocalLogPath(local)) {
        setStatus(tr("Cannot read file: %1").arg(sanitizeText(pathOrUrl, 100)));
        return;
    }

    bool denied = false;
    const QString txt = readTailUtf8(local, kMaxLogReadBytes, true, &denied);
    if (denied) {
        setStatus(tr("Permission denied: %1").arg(sanitizeText(QFileInfo(local).fileName(), 80)));
        return;
    }

    m_customFilePath = QFileInfo(local).absoluteFilePath();
    m_customFileName = sanitizeText(QFileInfo(local).fileName(), 80);
    m_customEntries = parseSyslogLines(txt, QStringLiteral("file"), m_customFilePath);
    finalizeEntries(m_customEntries, QDateTime::currentDateTime());

    m_activeCategory = QStringLiteral("file");
    m_selectedEntryId = -1;
    emit snapshotChanged();
    rebuildFiltered();
}

void LogsController::openExternalUrl(const QString &url)
{
    if (!isSafeExternalUrl(url))
        return;
    QDesktopServices::openUrl(QUrl(url, QUrl::StrictMode));
}

void LogsController::clearStatusMessage()
{
    if (m_statusMessage.isEmpty())
        return;
    m_statusMessage.clear();
    emit statusMessageChanged();
}

QVariantMap LogsController::buildEntryMap(const LogEntry &e) const
{
    QVariantMap m;
    m.insert(QStringLiteral("id"), e.id);
    m.insert(QStringLiteral("category"), e.category);
    QString sevKey = QStringLiteral("info");
    QString sevShort = tr("INFO");
    QString sevFull = tr("INFO");
    if (e.severity == LogSeverity::Error) {
        sevKey = QStringLiteral("error");
        sevShort = tr("ERR");
        sevFull = tr("ERROR");
    } else if (e.severity == LogSeverity::Warning) {
        sevKey = QStringLiteral("warning");
        sevShort = tr("WARN");
        sevFull = tr("WARNING");
    }
    m.insert(QStringLiteral("severityKey"), sevKey);
    m.insert(QStringLiteral("severityShort"), sevShort);
    m.insert(QStringLiteral("severityFull"), sevFull);
    m.insert(QStringLiteral("timestamp"), e.timestamp);
    m.insert(QStringLiteral("service"), e.service);
    m.insert(QStringLiteral("message"), e.message);
    m.insert(QStringLiteral("detailNote"), e.detailNote);
    m.insert(QStringLiteral("rawLine"), e.rawLine);
    m.insert(QStringLiteral("sourcePath"), e.sourcePath);
    m.insert(QStringLiteral("metaSummary"),
             tr("Source: %1  ·  Service: %2  ·  %3").arg(e.sourcePath, e.service, e.timestamp));
    return m;
}

void LogsController::recountCategories()
{
    m_importantCount = 0;
    m_systemCount = 0;
    m_kernelCount = 0;
    m_desktopCount = 0;
    m_authCount = 0;
    m_servicesCount = 0;

    for (const LogEntry &e : m_snapshot.entries) {
        if (e.severity == LogSeverity::Error || e.severity == LogSeverity::Warning)
            ++m_importantCount;
        if (e.category == QStringLiteral("system")) ++m_systemCount;
        else if (e.category == QStringLiteral("kernel")) ++m_kernelCount;
        else if (e.category == QStringLiteral("desktop")) ++m_desktopCount;
        else if (e.category == QStringLiteral("auth")) ++m_authCount;
        else if (e.category == QStringLiteral("services")) ++m_servicesCount;
    }
}

void LogsController::rebuildFiltered()
{
    m_filteredEntries.clear();
    m_filteredModel.clear();
    m_activeErrorCount = 0;
    m_activeWarningCount = 0;

    const QString q = m_searchQuery.trimmed().toLower();
    const QVector<LogEntry> &pool = (m_activeCategory == QStringLiteral("file"))
        ? m_customEntries
        : m_snapshot.entries;

    bool selectedVisible = false;
    qint64 firstId = -1;

    for (const LogEntry &e : pool) {
        if (m_activeCategory == QStringLiteral("important")) {
            if (e.severity == LogSeverity::Info)
                continue;
        } else if (m_activeCategory != QStringLiteral("file")) {
            if (e.category != m_activeCategory)
                continue;
        }

        if (e.severity == LogSeverity::Error) ++m_activeErrorCount;
        else if (e.severity == LogSeverity::Warning) ++m_activeWarningCount;

        if (m_severityFilter == QStringLiteral("error") && e.severity != LogSeverity::Error)
            continue;
        if (m_severityFilter == QStringLiteral("warning") && e.severity != LogSeverity::Warning)
            continue;
        if (m_severityFilter == QStringLiteral("info") && e.severity != LogSeverity::Info)
            continue;

        if (!q.isEmpty()) {
            const bool hit = e.message.toLower().contains(q)
                || e.service.toLower().contains(q)
                || e.timestamp.toLower().contains(q)
                || e.sourcePath.toLower().contains(q);
            if (!hit)
                continue;
        }

        if (firstId < 0)
            firstId = e.id;
        if (e.id == m_selectedEntryId)
            selectedVisible = true;

        m_filteredEntries.append(e);
        m_filteredModel.append(buildEntryMap(e));
    }

    if (!selectedVisible)
        m_selectedEntryId = firstId;

    emit filterChanged();
    updateSelectionMap();
}

void LogsController::updateSelectionMap()
{
    m_selectedEntryMap.clear();
    for (const LogEntry &e : m_filteredEntries) {
        if (e.id == m_selectedEntryId) {
            m_selectedEntryMap = buildEntryMap(e);
            break;
        }
    }
    emit selectionChanged();
}

void LogsController::setStatus(const QString &msg)
{
    m_statusMessage = msg;
    emit statusMessageChanged();
}
