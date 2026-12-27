#pragma once

#include "backend/log_backend.h"

#include <QFutureWatcher>
#include <QObject>
#include <QString>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>
#include <memory>

class LogsController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("LogsController is provided as an initial property from C++.")

    Q_PROPERTY(QString appVersion READ appVersion CONSTANT)
    Q_PROPERTY(bool demoMode READ demoMode CONSTANT)
    Q_PROPERTY(bool startDark READ startDark CONSTANT)

    Q_PROPERTY(QString osRelease READ osRelease NOTIFY snapshotChanged)
    Q_PROPERTY(QString sourceSummary READ sourceSummary NOTIFY snapshotChanged)
    Q_PROPERTY(int readableSourceCount READ readableSourceCount NOTIFY snapshotChanged)

    Q_PROPERTY(QString activeCategory READ activeCategory WRITE setActiveCategory NOTIFY filterChanged)
    Q_PROPERTY(QString severityFilter READ severityFilter WRITE setSeverityFilter NOTIFY filterChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQuery NOTIFY filterChanged)
    Q_PROPERTY(bool liveMode READ liveMode WRITE setLiveMode NOTIFY liveModeChanged)

    Q_PROPERTY(QString activeCategoryTitle READ activeCategoryTitle NOTIFY filterChanged)
    Q_PROPERTY(bool activeCategoryRestricted READ activeCategoryRestricted NOTIFY filterChanged)
    Q_PROPERTY(QString activeCategoryRestrictionNote READ activeCategoryRestrictionNote NOTIFY filterChanged)

    Q_PROPERTY(int importantCount READ importantCount NOTIFY snapshotChanged)
    Q_PROPERTY(int systemCount READ systemCount NOTIFY snapshotChanged)
    Q_PROPERTY(int kernelCount READ kernelCount NOTIFY snapshotChanged)
    Q_PROPERTY(int desktopCount READ desktopCount NOTIFY snapshotChanged)
    Q_PROPERTY(int authCount READ authCount NOTIFY snapshotChanged)
    Q_PROPERTY(bool authRestricted READ authRestricted NOTIFY snapshotChanged)
    Q_PROPERTY(int servicesCount READ servicesCount NOTIFY snapshotChanged)

    Q_PROPERTY(bool hasCustomFile READ hasCustomFile NOTIFY snapshotChanged)
    Q_PROPERTY(QString customFileName READ customFileName NOTIFY snapshotChanged)
    Q_PROPERTY(int customFileCount READ customFileCount NOTIFY snapshotChanged)

    Q_PROPERTY(int activeErrorCount READ activeErrorCount NOTIFY filterChanged)
    Q_PROPERTY(int activeWarningCount READ activeWarningCount NOTIFY filterChanged)
    Q_PROPERTY(QVariantList filteredEntries READ filteredEntries NOTIFY filterChanged)

    Q_PROPERTY(double selectedEntryId READ selectedEntryIdValue NOTIFY selectionChanged)
    Q_PROPERTY(bool hasSelection READ hasSelection NOTIFY selectionChanged)
    Q_PROPERTY(QVariantMap selectedEntry READ selectedEntry NOTIFY selectionChanged)

    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)

public:
    explicit LogsController(std::unique_ptr<freesbee::logs::LogBackend> backend,
                            bool startDark = false,
                            const QString &initialCategory = QStringLiteral("system"),
                            const QString &initialFile = {},
                            QObject *parent = nullptr);
    ~LogsController() override;

    QString appVersion() const;
    bool demoMode() const { return m_backend && m_backend->isDemo(); }
    bool startDark() const { return m_startDark; }

    QString osRelease() const { return m_snapshot.osRelease; }
    QString sourceSummary() const { return m_snapshot.sourceSummary; }
    int readableSourceCount() const { return m_snapshot.readableSourceCount; }

    QString activeCategory() const { return m_activeCategory; }
    void setActiveCategory(const QString &cat);

    QString severityFilter() const { return m_severityFilter; }
    void setSeverityFilter(const QString &sev);

    QString searchQuery() const { return m_searchQuery; }
    void setSearchQuery(const QString &q);

    bool liveMode() const { return m_liveMode; }
    void setLiveMode(bool on);

    QString activeCategoryTitle() const;
    bool activeCategoryRestricted() const;
    QString activeCategoryRestrictionNote() const;

    int importantCount() const { return m_importantCount; }
    int systemCount() const { return m_systemCount; }
    int kernelCount() const { return m_kernelCount; }
    int desktopCount() const { return m_desktopCount; }
    int authCount() const { return m_authCount; }
    bool authRestricted() const;
    int servicesCount() const { return m_servicesCount; }

    bool hasCustomFile() const { return !m_customFilePath.isEmpty(); }
    QString customFileName() const { return m_customFileName; }
    int customFileCount() const { return static_cast<int>(m_customEntries.size()); }

    int activeErrorCount() const { return m_activeErrorCount; }
    int activeWarningCount() const { return m_activeWarningCount; }
    QVariantList filteredEntries() const { return m_filteredModel; }

    // A double for QML, whose numbers hold the 53-bit ids exactly.
    double selectedEntryIdValue() const { return double(m_selectedEntryId); }
    bool hasSelection() const { return !m_selectedEntryMap.isEmpty(); }
    QVariantMap selectedEntry() const { return m_selectedEntryMap; }

    QString statusMessage() const { return m_statusMessage; }

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void selectEntry(double id);
    // Where the entry is in filteredEntries, or -1: the view uses it to stay
    // on the same lines when new ones arrive.
    Q_INVOKABLE int indexOfEntry(double id) const;
    Q_INVOKABLE void copySelectedEntry();
    Q_INVOKABLE void exportFiltered(const QString &path);
    Q_INVOKABLE void openCustomFile(const QString &pathOrUrl);
    Q_INVOKABLE void openExternalUrl(const QString &url);
    Q_INVOKABLE void clearStatusMessage();

signals:
    void snapshotChanged();
    void filterChanged();
    void selectionChanged();
    void liveModeChanged();
    void statusMessageChanged();
    // Just before a refresh replaces filteredEntries (not when a filter does).
    void entriesAboutToRefresh();

private:
    // What a refresh reads, off the UI thread.
    struct Loaded {
        freesbee::logs::LogSnapshot snapshot;
        QString customPath;
        QVector<freesbee::logs::LogEntry> customEntries;
    };
    static Loaded load(freesbee::logs::LogBackend *backend, const QString &customPath);
    void apply(Loaded &&loaded, bool force);
    static QVector<freesbee::logs::LogEntry> loadCustom(const QString &path);

    QVariantMap buildEntryMap(const freesbee::logs::LogEntry &e) const;
    void recountCategories();
    void rebuildFiltered();
    void updateSelectionMap();
    void setStatus(const QString &msg);

    std::unique_ptr<freesbee::logs::LogBackend> m_backend;
    freesbee::logs::LogSnapshot m_snapshot;
    bool m_startDark = false;

    QString m_activeCategory = QStringLiteral("system");
    QString m_severityFilter = QStringLiteral("all");
    QString m_searchQuery;
    bool m_liveMode = false;
    QTimer m_liveTimer;
    QFutureWatcher<Loaded> m_loader;
    bool m_refreshAgain = false;   // asked for while a refresh was running

    int m_importantCount = 0;
    int m_systemCount = 0;
    int m_kernelCount = 0;
    int m_desktopCount = 0;
    int m_authCount = 0;
    int m_servicesCount = 0;

    QString m_customFilePath;
    QString m_customFileName;
    QVector<freesbee::logs::LogEntry> m_customEntries;

    int m_activeErrorCount = 0;
    int m_activeWarningCount = 0;
    QVector<freesbee::logs::LogEntry> m_filteredEntries;
    QVariantList m_filteredModel;

    qint64 m_selectedEntryId = -1;
    QVariantMap m_selectedEntryMap;
    QString m_statusMessage;
};
