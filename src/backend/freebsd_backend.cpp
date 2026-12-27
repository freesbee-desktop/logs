#include "backend/freebsd_backend.h"
#include "backend/demo_backend.h"
#include "log_parsers.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QProcess>

#include <sys/types.h>
#include <sys/sysctl.h>

namespace freesbee::logs {

namespace {

bool runReadOnlyCommand(const QString &absPath, const QStringList &args, QString *stdoutOut)
{
    const QFileInfo fi(absPath);
    if (!fi.exists() || !fi.isExecutable())
        return false;

    QProcess proc;
    proc.start(absPath, args);
    if (!proc.waitForStarted(3000))
        return false;
    if (!proc.waitForFinished(6000)) {
        proc.kill();
        proc.waitForFinished(1000);
        return false;
    }

    if (stdoutOut)
        *stdoutOut = QString::fromUtf8(proc.readAllStandardOutput().left(kMaxLogReadBytes));
    return proc.exitStatus() == QProcess::NormalExit && proc.exitCode() == 0;
}

QString readSysctlString(const char *name)
{
    size_t len = 0;
    if (::sysctlbyname(name, nullptr, &len, nullptr, 0) != 0 || len == 0 || len > 1024)
        return {};
    QByteArray buf(static_cast<int>(len), '\0');
    if (::sysctlbyname(name, buf.data(), &len, nullptr, 0) != 0)
        return {};
    return sanitizeText(QString::fromLocal8Bit(buf.constData()), 80);
}

} // namespace

LogSnapshot FreeBsdBackend::query()
{
    LogSnapshot snap;
    const QString osType = readSysctlString("kern.ostype");
    const QString osRel = readSysctlString("kern.osrelease");
    snap.osRelease = (osType + QLatin1Char(' ') + osRel).trimmed();
    if (snap.osRelease.isEmpty())
        snap.osRelease = QStringLiteral("FreeBSD");
    snap.sourceSummary = QStringLiteral("syslogd · dmesg · Freesbee");

    auto appendEntries = [&](QVector<LogEntry> &&list) {
        for (LogEntry &e : list)
            snap.entries.append(std::move(e));
    };

    // 1. System: /var/log/messages
    {
        bool denied = false;
        const QString txt = readTailUtf8(QStringLiteral("/var/log/messages"), kMaxLogReadBytes, true, &denied);
        const bool ok = !denied && QFileInfo::exists(QStringLiteral("/var/log/messages"));
        if (ok) ++snap.readableSourceCount;
        snap.sources.insert(QStringLiteral("system"), {
            QStringLiteral("system"), QStringLiteral("/var/log/messages"), ok, denied,
            denied ? QCoreApplication::translate("FreeBsdBackend", "Permission required to read /var/log/messages.") : QString()
        });
        if (!txt.isEmpty())
            appendEntries(parseSyslogLines(txt, QStringLiteral("system"), QStringLiteral("/var/log/messages")));
    }

    // 2. Kernel: /sbin/dmesg (fallback /var/run/dmesg.boot)
    {
        QString dmesgOut;
        QString src = QStringLiteral("/sbin/dmesg");
        bool ok = runReadOnlyCommand(QStringLiteral("/sbin/dmesg"), {}, &dmesgOut);
        if (!ok || dmesgOut.trimmed().isEmpty()) {
            bool denied = false;
            src = QStringLiteral("/var/run/dmesg.boot");
            dmesgOut = readTailUtf8(src, kMaxLogReadBytes, true, &denied);
            ok = !dmesgOut.isEmpty();
        }
        if (ok) ++snap.readableSourceCount;
        snap.sources.insert(QStringLiteral("kernel"), {
            QStringLiteral("kernel"), src, ok, false, {}
        });
        if (!dmesgOut.isEmpty())
            appendEntries(parseDmesgLines(dmesgOut, src));
    }

    // 3. Desktop: $XDG_STATE_HOME/freesbee/*.log
    {
        QString stateRoot = qEnvironmentVariable("XDG_STATE_HOME");
        if (stateRoot.isEmpty())
            stateRoot = QDir::homePath() + QStringLiteral("/.local/state");
        const QDir fbDir(stateRoot + QStringLiteral("/freesbee"));
        bool any = false;
        if (fbDir.exists()) {
            const QStringList files = fbDir.entryList({QStringLiteral("*.log")}, QDir::Files | QDir::Readable);
            for (const QString &f : files) {
                const QString full = fbDir.filePath(f);
                const QString txt = readTailUtf8(full, kMaxLogReadBytes / 4, true);
                if (!txt.isEmpty()) {
                    any = true;
                    appendEntries(parseSyslogLines(txt, QStringLiteral("desktop"), full, 1000));
                }
            }
        }
        if (any) ++snap.readableSourceCount;
        snap.sources.insert(QStringLiteral("desktop"), {
            QStringLiteral("desktop"), QStringLiteral("~/.local/state/freesbee/session.log"), true, false, {}
        });
    }

    // 4. Security & Auth: /var/log/auth.log and /var/log/security
    {
        bool deniedAuth = false;
        bool deniedSec = false;
        const QString authTxt = readTailUtf8(QStringLiteral("/var/log/auth.log"), kMaxLogReadBytes / 2, true, &deniedAuth);
        const QString secTxt = readTailUtf8(QStringLiteral("/var/log/security"), kMaxLogReadBytes / 2, true, &deniedSec);
        const bool anyDenied = (deniedAuth || deniedSec) && authTxt.isEmpty() && secTxt.isEmpty();
        if (!authTxt.isEmpty() || !secTxt.isEmpty())
            ++snap.readableSourceCount;
        // One of the two readable: its lines show, with a note about the other.
        QString note;
        if (anyDenied)
            note = QCoreApplication::translate(
                "FreeBsdBackend",
                "FreeBSD sets /var/log/auth.log and /var/log/security to 0600 (root only) by default. "
                "Logs never elevates privileges. You can open any readable .log file via File → Open Log File…");
        else if (deniedAuth || deniedSec)
            note = QCoreApplication::translate("FreeBsdBackend", "%1 is readable only by root, so its lines are not shown.")
                       .arg(deniedAuth ? QStringLiteral("/var/log/auth.log") : QStringLiteral("/var/log/security"));
        snap.sources.insert(QStringLiteral("auth"), {
            QStringLiteral("auth"), QStringLiteral("/var/log/auth.log"), !anyDenied, anyDenied, note
        });
        if (!authTxt.isEmpty())
            appendEntries(parseSyslogLines(authTxt, QStringLiteral("auth"), QStringLiteral("/var/log/auth.log"), 2500));
        if (!secTxt.isEmpty())
            appendEntries(parseSyslogLines(secTxt, QStringLiteral("auth"), QStringLiteral("/var/log/security"), 2500));
    }

    // 5. Services: /var/log/daemon.log and /var/log/cron
    {
        bool deniedDaemon = false;
        bool deniedCron = false;
        const QString daemonTxt = readTailUtf8(QStringLiteral("/var/log/daemon.log"), kMaxLogReadBytes / 2, true, &deniedDaemon);
        const QString cronTxt = readTailUtf8(QStringLiteral("/var/log/cron"), kMaxLogReadBytes / 2, true, &deniedCron);
        const bool anyDenied = (deniedDaemon || deniedCron) && daemonTxt.isEmpty() && cronTxt.isEmpty();
        if (!daemonTxt.isEmpty() || !cronTxt.isEmpty())
            ++snap.readableSourceCount;
        QString note;
        if (anyDenied)
            note = QCoreApplication::translate("FreeBsdBackend", "Permission required to read /var/log/daemon.log or /var/log/cron.");
        else if (deniedDaemon || deniedCron)
            note = QCoreApplication::translate("FreeBsdBackend", "%1 is readable only by root, so its lines are not shown.")
                       .arg(deniedDaemon ? QStringLiteral("/var/log/daemon.log") : QStringLiteral("/var/log/cron"));
        snap.sources.insert(QStringLiteral("services"), {
            QStringLiteral("services"), QStringLiteral("/var/log/daemon.log · cron"), !anyDenied, anyDenied, note
        });
        if (!daemonTxt.isEmpty())
            appendEntries(parseSyslogLines(daemonTxt, QStringLiteral("services"), QStringLiteral("/var/log/daemon.log"), 2500));
        if (!cronTxt.isEmpty())
            appendEntries(parseSyslogLines(cronTxt, QStringLiteral("services"), QStringLiteral("/var/log/cron"), 2500));
    }

    return snap;
}

std::unique_ptr<LogBackend> createLogBackend(bool demoMode, bool demoRestricted)
{
    if (demoMode || demoRestricted)
        return std::make_unique<DemoBackend>(demoRestricted);
    return std::make_unique<FreeBsdBackend>();
}

} // namespace freesbee::logs
