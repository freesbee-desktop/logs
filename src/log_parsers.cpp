#include "log_parsers.h"

#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QRegularExpression>
#include <QUrl>
#include <algorithm>

namespace freesbee::logs {

namespace {

QString stripAnsiEscapes(const QString &raw)
{
    static const QRegularExpression ansiRe(QStringLiteral("\\x1B\\[[0-9;?]*[ -/]*[@-~]"));
    QString s = raw;
    s.remove(ansiRe);
    return s;
}

} // namespace

QString sanitizeText(const QString &raw, int maxLength)
{
    const QString noAnsi = stripAnsiEscapes(raw);
    QString out;
    out.reserve(qMin(noAnsi.size(), static_cast<qsizetype>(maxLength)));
    for (const QChar ch : noAnsi) {
        if (out.size() >= maxLength)
            break;
        const ushort code = ch.unicode();
        if (code < 0x20 || code == 0x7F) {
            if (code == '\t' || code == '\n' || code == '\r')
                out.append(QLatin1Char(' '));
            continue;
        }
        if ((code >= 0x202A && code <= 0x202E) || (code >= 0x2066 && code <= 0x2069))
            continue;
        out.append(ch);
    }
    return out.trimmed();
}

bool isSafeLocalLogPath(const QString &path)
{
    if (path.isEmpty() || path.size() > 4096 || path.contains(QStringLiteral("://")))
        return false;
    for (const QChar ch : path) {
        if (ch.unicode() < 0x20 || ch.unicode() == 0x7F)
            return false;
    }
    const QFileInfo fi(path);
    return fi.exists() && fi.isFile() && !fi.isSymLink() && fi.isReadable();
}

bool isSafeExportPath(const QString &path)
{
    if (path.isEmpty() || path.size() > 4096 || path.contains(QStringLiteral("://")))
        return false;
    for (const QChar ch : path) {
        if (ch.unicode() < 0x20 || ch.unicode() == 0x7F)
            return false;
    }
    const QFileInfo fi(path);
    if (fi.exists() && (fi.isSymLink() || fi.isDir()))
        return false;
    return true;
}

bool isSafeExternalUrl(const QString &url)
{
    if (url.isEmpty() || url.size() > 2048)
        return false;
    for (const QChar ch : url) {
        if (ch.unicode() <= 0x20 || ch.unicode() == 0x7F)
            return false;
    }
    const QUrl parsed(url, QUrl::StrictMode);
    if (!parsed.isValid() || parsed.scheme() != QStringLiteral("https"))
        return false;
    if (parsed.host().isEmpty() || !parsed.userInfo().isEmpty())
        return false;
    return true;
}

LogSeverity classifySeverity(const QString &service, const QString &message)
{
    const QString m = (service + QLatin1Char(' ') + message).toLower();

    static const QStringList kErrorTerms = {
        QStringLiteral("error"), QStringLiteral("failed"), QStringLiteral("failure"),
        QStringLiteral("panic"), QStringLiteral("fatal"), QStringLiteral("crit"),
        QStringLiteral("denied"), QStringLiteral("segfault"), QStringLiteral("corrupt"),
        QStringLiteral("timeout"), QStringLiteral("i/o err"), QStringLiteral("cannot "),
        QStringLiteral("unable to"), QStringLiteral("firmware recovery"),
    };
    for (const QString &term : kErrorTerms) {
        if (m.contains(term)) {
            // Not on "0 errors", "no errors" or ZFS's "No known data errors"
            // (but "10 errors" is one): only when every "error" in the line
            // is one of those.
            if (term == QStringLiteral("error")) {
                static const QRegularExpression benign(
                    QStringLiteral("(?<![0-9])(0|no|no known data) errors?\\b"));
                static const QRegularExpression anyError(QStringLiteral("error"));
                QString rest = m;
                rest.remove(benign);
                if (!rest.contains(anyError))
                    continue;
            }
            return LogSeverity::Error;
        }
    }

    static const QStringList kWarnTerms = {
        QStringLiteral("warn"), QStringLiteral("deprecated"), QStringLiteral("retry"),
        QStringLiteral("retrying"), QStringLiteral("busy"), QStringLiteral("slow"),
        QStringLiteral("degraded"), QStringLiteral("capacity reached"), QStringLiteral("throttl"),
    };
    for (const QString &term : kWarnTerms) {
        if (m.contains(term))
            return LogSeverity::Warning;
    }
    return LogSeverity::Info;
}

QString readTailUtf8(const QString &filePath,
                     qint64 maxBytes,
                     bool refuseSymlinks,
                     bool *permissionDeniedOut)
{
    if (permissionDeniedOut)
        *permissionDeniedOut = false;

    const QFileInfo fi(filePath);
    if (!fi.exists())
        return {};
    if (refuseSymlinks && fi.isSymLink())
        return {};
    if (!fi.isFile())
        return {};
    if (!fi.isReadable()) {
        if (permissionDeniedOut)
            *permissionDeniedOut = true;
        return {};
    }

    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly)) {
        if (permissionDeniedOut && f.error() == QFileDevice::PermissionsError)
            *permissionDeniedOut = true;
        return {};
    }

    const qint64 sz = f.size();
    bool trimmedHead = false;
    if (sz > maxBytes) {
        f.seek(sz - maxBytes);
        trimmedHead = true;
    }
    QByteArray data = f.read(maxBytes);
    if (trimmedHead) {
        const qsizetype nl = data.indexOf('\n');
        if (nl >= 0 && nl + 1 < data.size())
            data = data.mid(nl + 1);
    }
    return QString::fromUtf8(data);
}

QVector<LogEntry> parseSyslogLines(const QString &content,
                                   const QString &category,
                                   const QString &sourcePath,
                                   int maxLines)
{
    // BSD syslog: "Dec 27 17:14:09 host proc[123]: message"
    static const QRegularExpression bsdRe(
        QStringLiteral("^([A-Z][a-z]{2}\\s+\\d{1,2}\\s+\\d{2}:\\d{2}:\\d{2})\\s+(\\S+)\\s+([^:\\s]+):\\s*(.+)$"));
    // ISO-8601 syslog: "2026-12-27T17:14:09+00:00 host proc[123]: message"
    static const QRegularExpression isoRe(
        QStringLiteral("^(\\d{4}-\\d{2}-\\d{2}[T ]\\d{2}:\\d{2}:\\d{2})\\S*\\s+(\\S+)\\s+([^:\\s]+):\\s*(.+)$"));

    const QStringList lines = content.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    const qsizetype startIdx = lines.size() > maxLines ? (lines.size() - maxLines) : 0;

    QVector<LogEntry> out;
    out.reserve(static_cast<int>(lines.size() - startIdx));

    // Newest first for immediate triage
    for (qsizetype i = lines.size() - 1; i >= startIdx; --i) {
        const QString raw = sanitizeText(lines[i], 1024);
        if (raw.isEmpty())
            continue;

        LogEntry e;
        e.category = category;
        e.sourcePath = sourcePath;
        e.rawLine = raw;

        QRegularExpressionMatch m = bsdRe.match(raw);
        if (!m.hasMatch())
            m = isoRe.match(raw);

        if (m.hasMatch()) {
            e.timestamp = sanitizeText(m.captured(1), 32);
            e.service = sanitizeText(m.captured(3), 48);
            e.message = sanitizeText(m.captured(4), 512);
        } else {
            e.timestamp = QStringLiteral("—");
            e.service = QFileInfo(sourcePath).fileName();
            e.message = sanitizeText(raw, 512);
        }

        e.severity = classifySeverity(e.service, e.message);
        out.append(e);
    }
    return out;
}

QVector<LogEntry> parseDmesgLines(const QString &content,
                                  const QString &sourcePath,
                                  int maxLines)
{
    static const QRegularExpression bracketTsRe(QStringLiteral("^\\[\\s*([0-9.]+)\\]\\s+(.+)$"));
    static const QRegularExpression prefixRe(QStringLiteral("^([A-Za-z0-9_.-]{2,24}):\\s+(.+)$"));

    const QStringList lines = content.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    const qsizetype startIdx = lines.size() > maxLines ? (lines.size() - maxLines) : 0;

    QVector<LogEntry> out;
    out.reserve(static_cast<int>(lines.size() - startIdx));

    for (qsizetype i = lines.size() - 1; i >= startIdx; --i) {
        QString raw = sanitizeText(lines[i], 1024);
        if (raw.isEmpty())
            continue;

        LogEntry e;
        e.category = QStringLiteral("kernel");
        e.sourcePath = sourcePath;
        e.rawLine = raw;
        e.timestamp = QStringLiteral("boot");
        e.service = QStringLiteral("kernel");

        QString body = raw;
        const auto bm = bracketTsRe.match(body);
        if (bm.hasMatch()) {
            e.timestamp = QStringLiteral("+") + bm.captured(1) + QStringLiteral("s");
            body = bm.captured(2);
        }

        const auto pm = prefixRe.match(body);
        if (pm.hasMatch()) {
            e.service = sanitizeText(pm.captured(1), 32);
            e.message = sanitizeText(pm.captured(2), 512);
        } else {
            e.message = sanitizeText(body, 512);
        }

        e.severity = classifySeverity(e.service, e.message);
        out.append(e);
    }
    return out;
}

qint64 parseLogTime(const QString &timestamp, const QDateTime &now)
{
    static const QRegularExpression bsdRe(
        QStringLiteral("^([A-Z][a-z]{2})\\s+(\\d{1,2})\\s+(\\d{2}):(\\d{2}):(\\d{2})$"));
    static const QStringList months = {
        QStringLiteral("Jan"), QStringLiteral("Feb"), QStringLiteral("Mar"), QStringLiteral("Apr"),
        QStringLiteral("May"), QStringLiteral("Jun"), QStringLiteral("Jul"), QStringLiteral("Aug"),
        QStringLiteral("Sep"), QStringLiteral("Oct"), QStringLiteral("Nov"), QStringLiteral("Dec"),
    };
    const QString ts = timestamp.trimmed();
    const auto m = bsdRe.match(ts);
    if (m.hasMatch()) {
        const int month = months.indexOf(m.captured(1)) + 1;
        if (month == 0)
            return 0;
        const QTime time(m.captured(3).toInt(), m.captured(4).toInt(), m.captured(5).toInt());
        // syslog leaves out the year: this year, unless that is in the
        // future (a December line read in January), then last year.
        for (int year = now.date().year(); year >= now.date().year() - 1; --year) {
            const QDateTime dt(QDate(year, month, m.captured(2).toInt()), time, now.timeZone());
            if (dt.isValid() && dt <= now.addDays(1))
                return dt.toSecsSinceEpoch();
        }
        return 0;
    }
    QDateTime iso = QDateTime::fromString(ts.left(19).replace(QLatin1Char(' '), QLatin1Char('T')), Qt::ISODate);
    if (iso.isValid()) {
        iso.setTimeZone(now.timeZone());
        return iso.toSecsSinceEpoch();
    }
    return 0;
}

void finalizeEntries(QVector<LogEntry> &entries, const QDateTime &now)
{
    // Each source lists newest first, so walking backwards meets a line's
    // repeats oldest first: the n-th identical line keeps n as lines are
    // added after it.
    QHash<QString, int> seen;
    for (qsizetype i = entries.size() - 1; i >= 0; --i) {
        LogEntry &e = entries[i];
        e.epochSecs = parseLogTime(e.timestamp, now);
        const QString key = e.category + QChar(0) + e.sourcePath + QChar(0) + e.rawLine;
        const int repeat = seen.value(key, 0);
        seen.insert(key, repeat + 1);
        const size_t h = qHashMulti(0, key, repeat);
        e.id = qint64(quint64(h) & ((quint64(1) << 53) - 1));
        if (e.id <= 0)
            e.id = 1;   // -1 means no selection
    }
    std::stable_sort(entries.begin(), entries.end(), [](const LogEntry &a, const LogEntry &b) {
        if ((a.epochSecs > 0) != (b.epochSecs > 0))
            return a.epochSecs > 0;
        return a.epochSecs > b.epochSecs;
    });
}

} // namespace freesbee::logs
