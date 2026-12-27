#pragma once

#include <QHash>
#include <QString>
#include <QVector>

namespace freesbee::logs {

enum class LogSeverity {
    Info = 0,
    Warning,
    Error
};

struct LogEntry {
    // Stable across refreshes (see finalizeEntries): the same line keeps its
    // id when new lines arrive, so the selection stays on it. Fits in 53 bits,
    // which a QML number holds exactly.
    qint64 id = 0;
    qint64 epochSecs = 0;  // when it was logged, 0 if the line does not say
    QString category;    // "system", "kernel", "desktop", "auth", "services", "file"
    LogSeverity severity = LogSeverity::Info;
    QString timestamp;
    QString service;
    QString message;
    QString detailNote;  // optional secondary context
    QString rawLine;
    QString sourcePath;
};

struct CategorySourceInfo {
    QString category;
    QString sourceLabel;
    bool readable = true;
    bool permissionDenied = false;
    QString restrictionNote;

    bool operator==(const CategorySourceInfo &o) const
    {
        return category == o.category && sourceLabel == o.sourceLabel && readable == o.readable
            && permissionDenied == o.permissionDenied && restrictionNote == o.restrictionNote;
    }
};

struct LogSnapshot {
    QString osRelease;
    QString sourceSummary;
    int readableSourceCount = 0;
    QVector<LogEntry> entries;
    QHash<QString, CategorySourceInfo> sources;
};

} // namespace freesbee::logs
