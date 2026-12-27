#include "backend/linux_backend.h"
#include "backend/demo_backend.h"
#include "log_parsers.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>

namespace freesbee::logs {

LogSnapshot LinuxBackend::query()
{
    LogSnapshot snap;
    snap.osRelease = QStringLiteral("Linux (dev mode)");
    snap.sourceSummary = QStringLiteral("Local /var/log · Freesbee");

    auto tryRead = [&](const QString &cat, const QString &path, bool dmesg = false) {
        bool denied = false;
        const QString txt = readTailUtf8(path, kMaxLogReadBytes / 2, true, &denied);
        const bool ok = !denied && !txt.isEmpty();
        if (ok) ++snap.readableSourceCount;
        snap.sources.insert(cat, {
            cat, path, !denied, denied,
            denied ? QCoreApplication::translate(
                         "LinuxBackend",
                         "Permission required to read %1. Run freesbee-logs --demo to preview FreeBSD logs.").arg(path)
                   : QString()
        });
        if (!txt.isEmpty()) {
            auto parsed = dmesg ? parseDmesgLines(txt, path, 2000)
                                : parseSyslogLines(txt, cat, path, 2000);
            for (LogEntry &e : parsed)
                snap.entries.append(std::move(e));
        }
    };

    tryRead(QStringLiteral("system"), QFileInfo::exists(QStringLiteral("/var/log/syslog"))
                                          ? QStringLiteral("/var/log/syslog")
                                          : QStringLiteral("/var/log/messages"));
    tryRead(QStringLiteral("kernel"), QStringLiteral("/var/log/dmesg"), true);
    tryRead(QStringLiteral("auth"), QStringLiteral("/var/log/auth.log"));

    snap.sources.insert(QStringLiteral("desktop"), {QStringLiteral("desktop"), QStringLiteral("~/.local/state/freesbee/"), true, false, {}});
    snap.sources.insert(QStringLiteral("services"), {QStringLiteral("services"), QStringLiteral("/var/log/daemon.log"), true, false, {}});
    return snap;
}

std::unique_ptr<LogBackend> createLogBackend(bool demoMode, bool demoRestricted)
{
    if (demoMode || demoRestricted)
        return std::make_unique<DemoBackend>(demoRestricted);
    return std::make_unique<LinuxBackend>();
}

} // namespace freesbee::logs
