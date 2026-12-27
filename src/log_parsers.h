#pragma once

#include "log_types.h"

#include <QDateTime>
#include <QString>
#include <QVector>

namespace freesbee::logs {

constexpr qint64 kMaxLogReadBytes = 4LL * 1024LL * 1024LL;
constexpr int kMaxLogLinesPerSource = 5000;

QString sanitizeText(const QString &raw, int maxLength = 512);
bool isSafeLocalLogPath(const QString &path);
bool isSafeExportPath(const QString &path);
bool isSafeExternalUrl(const QString &url);

LogSeverity classifySeverity(const QString &service, const QString &message);

// Reads up to the last `maxBytes` of a regular file (skipping partial leading line).
// Refuses symbolic links when `refuseSymlinks` is true.
QString readTailUtf8(const QString &filePath,
                     qint64 maxBytes = kMaxLogReadBytes,
                     bool refuseSymlinks = true,
                     bool *permissionDeniedOut = nullptr);

QVector<LogEntry> parseSyslogLines(const QString &content,
                                   const QString &category,
                                   const QString &sourcePath,
                                   int maxLines = kMaxLogLinesPerSource);

QVector<LogEntry> parseDmesgLines(const QString &content,
                                  const QString &sourcePath,
                                  int maxLines = kMaxLogLinesPerSource);

// When a line was logged, from its timestamp: BSD syslog ("Dec 27 17:14:09",
// no year: the latest such time not after tomorrow) or ISO 8601. 0 if neither.
qint64 parseLogTime(const QString &timestamp, const QDateTime &now);

// Readies entries from the backends for the view: their time from the
// timestamp, a stable id from the source, the line and which repeat of it
// this is, and newest first across sources (lines with no time last, in the
// order they came).
void finalizeEntries(QVector<LogEntry> &entries, const QDateTime &now);

} // namespace freesbee::logs
