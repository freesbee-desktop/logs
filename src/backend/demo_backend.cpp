#include "backend/demo_backend.h"

#include <QCoreApplication>

namespace freesbee::logs {

DemoBackend::DemoBackend(bool authRestricted)
    : m_authRestricted(authRestricted)
{
}

LogSnapshot DemoBackend::query()
{
    LogSnapshot snap;
    snap.osRelease = QStringLiteral("FreeBSD 15.1-RELEASE");
    snap.sourceSummary = QStringLiteral("syslogd · dmesg · Freesbee");
    snap.readableSourceCount = m_authRestricted ? 5 : 6;

    snap.sources.insert(QStringLiteral("system"),
                        {QStringLiteral("system"), QStringLiteral("/var/log/messages"), true, false, {}});
    snap.sources.insert(QStringLiteral("kernel"),
                        {QStringLiteral("kernel"), QStringLiteral("dmesg · /var/run/dmesg.boot"), true, false, {}});
    snap.sources.insert(QStringLiteral("desktop"),
                        {QStringLiteral("desktop"), QStringLiteral("~/.local/state/freesbee/"), true, false, {}});
    snap.sources.insert(QStringLiteral("services"),
                        {QStringLiteral("services"), QStringLiteral("/var/log/daemon.log · cron"), true, false, {}});
    snap.sources.insert(QStringLiteral("auth"),
                        {QStringLiteral("auth"),
                         QStringLiteral("/var/log/auth.log"),
                         !m_authRestricted,
                         m_authRestricted,
                         m_authRestricted
                             ? QCoreApplication::translate(
                                   "DemoBackend",
                                   "FreeBSD sets /var/log/auth.log and /var/log/security to 0600 (root only) by default. "
                                   "Logs never elevates privileges. You can open any readable .log file via File → Open Log File…")
                             : QString()});

    auto add = [&](const QString &cat, LogSeverity sev, const QString &ts,
                   const QString &svc, const QString &msg, const QString &src,
                   const QString &note = {}) {
        LogEntry e;
        e.category = cat;
        e.severity = sev;
        e.timestamp = ts;
        e.service = svc;
        e.message = msg;
        e.detailNote = note;
        e.sourcePath = src;
        e.rawLine = QStringLiteral("%1 freesbee %2: %3").arg(ts, svc, msg);
        snap.entries.append(e);
    };

    // System (/var/log/messages)
    add(QStringLiteral("system"), LogSeverity::Error, QStringLiteral("Dec 27 17:14:09"), QStringLiteral("kernel"),
        QStringLiteral("rtw890: firmware recovery triggered after beacon timeout (0x42)"),
        QStringLiteral("/var/log/messages"),
        QStringLiteral("Driver recovered automatically in 180ms; interface wlan0 remained associated."));
    add(QStringLiteral("system"), LogSeverity::Warning, QStringLiteral("Dec 27 17:08:31"), QStringLiteral("zfs"),
        QStringLiteral("pool 'tank' capacity reached 78%; consider pruning old snapshots"),
        QStringLiteral("/var/log/messages"));
    add(QStringLiteral("system"), LogSeverity::Info, QStringLiteral("Dec 27 17:05:18"), QStringLiteral("pkg[2891]"),
        QStringLiteral("upgraded qt6-declarative: 6.12.0 -> 6.12.1"),
        QStringLiteral("/var/log/messages"));
    add(QStringLiteral("system"), LogSeverity::Info, QStringLiteral("Dec 27 16:58:02"), QStringLiteral("bectl[2840]"),
        QStringLiteral("created boot environment freesbee-2026-12-27-1658"),
        QStringLiteral("/var/log/messages"));
    add(QStringLiteral("system"), LogSeverity::Info, QStringLiteral("Dec 27 16:50:11"), QStringLiteral("freesbee-helperd"),
        QStringLiteral("authorized action time.set_timezone for uid 1001 (wheel)"),
        QStringLiteral("/var/log/messages"));
    add(QStringLiteral("system"), LogSeverity::Info, QStringLiteral("Dec 27 16:12:44"), QStringLiteral("dhclient[912]"),
        QStringLiteral("bound to 192.168.1.24 -- renewal in 43200 seconds"),
        QStringLiteral("/var/log/messages"));
    add(QStringLiteral("system"), LogSeverity::Info, QStringLiteral("Dec 27 15:40:01"), QStringLiteral("kernel"),
        QStringLiteral("amdgpu0: Display Core v3.2.301 initialized on Renoir"),
        QStringLiteral("/var/log/messages"));
    add(QStringLiteral("system"), LogSeverity::Info, QStringLiteral("Dec 27 15:39:58"), QStringLiteral("kernel"),
        QStringLiteral("nvd0: <Samsung SSD 990 PRO 1TB> NVMe namespace 1"),
        QStringLiteral("/var/log/messages"));

    // Kernel (dmesg)
    add(QStringLiteral("kernel"), LogSeverity::Info, QStringLiteral("boot"), QStringLiteral("amdgpu0"),
        QStringLiteral("drm: initialized amdgpu 3.57.0 on minor 0 (1920x1080@60)"),
        QStringLiteral("/sbin/dmesg"));
    add(QStringLiteral("kernel"), LogSeverity::Info, QStringLiteral("boot"), QStringLiteral("nvd0"),
        QStringLiteral("953869MB (1953525168 512 byte sectors)"),
        QStringLiteral("/sbin/dmesg"));
    add(QStringLiteral("kernel"), LogSeverity::Info, QStringLiteral("boot"), QStringLiteral("rtw890"),
        QStringLiteral("loaded firmware rtw89/rtw8852a_fw.bin"),
        QStringLiteral("/sbin/dmesg"));
    add(QStringLiteral("kernel"), LogSeverity::Info, QStringLiteral("boot"), QStringLiteral("ZFS"),
        QStringLiteral("OpenZFS 2.3.0 filesystem version 5 mounted zroot/ROOT/default"),
        QStringLiteral("/sbin/dmesg"));
    add(QStringLiteral("kernel"), LogSeverity::Info, QStringLiteral("boot"), QStringLiteral("pcm0"),
        QStringLiteral("<Realtek ALC257 (Analog)> on hdaa0 (OSS /dev/dsp0)"),
        QStringLiteral("/sbin/dmesg"));

    // Desktop (Freesbee session)
    add(QStringLiteral("desktop"), LogSeverity::Warning, QStringLiteral("Dec 27 15:22:04"), QStringLiteral("freesbee-shell"),
        QStringLiteral("Notification daemon slot busy; retrying D-Bus registration"),
        QStringLiteral("~/.local/state/freesbee/session.log"));
    add(QStringLiteral("desktop"), LogSeverity::Info, QStringLiteral("Dec 27 15:22:05"), QStringLiteral("freesbee-shell"),
        QStringLiteral("Wayland layer-shell top bar and dock ready on eDP-1 (scale 1.0)"),
        QStringLiteral("~/.local/state/freesbee/session.log"));
    add(QStringLiteral("desktop"), LogSeverity::Info, QStringLiteral("Dec 27 15:22:03"), QStringLiteral("labwc"),
        QStringLiteral("compositor started with seatd backend on /dev/dri/card0"),
        QStringLiteral("~/.local/state/freesbee/labwc.log"));
    add(QStringLiteral("desktop"), LogSeverity::Info, QStringLiteral("Dec 27 15:22:02"), QStringLiteral("freesbee-session"),
        QStringLiteral("starting Freesbee 0.45.0 desktop session for user jr"),
        QStringLiteral("~/.local/state/freesbee/session.log"));

    // Security & Auth
    if (!m_authRestricted) {
        add(QStringLiteral("auth"), LogSeverity::Error, QStringLiteral("Dec 27 16:41:12"), QStringLiteral("sshd[1402]"),
            QStringLiteral("Failed password for invalid user admin from 192.168.1.88 port 51204"),
            QStringLiteral("/var/log/auth.log"));
        add(QStringLiteral("auth"), LogSeverity::Info, QStringLiteral("Dec 27 16:50:10"), QStringLiteral("doas[2799]"),
            QStringLiteral("jr ran command jexec web-dev /bin/sh as root from /home/jr"),
            QStringLiteral("/var/log/auth.log"));
        add(QStringLiteral("auth"), LogSeverity::Info, QStringLiteral("Dec 27 15:21:58"), QStringLiteral("login"),
            QStringLiteral("PAM session opened for user jr on ttyv0"),
            QStringLiteral("/var/log/auth.log"));
    }

    // Services & Cron
    add(QStringLiteral("services"), LogSeverity::Info, QStringLiteral("Dec 27 17:00:00"), QStringLiteral("cron[3011]"),
        QStringLiteral("(root) CMD (/usr/libexec/atrun)"),
        QStringLiteral("/var/log/cron"));
    add(QStringLiteral("services"), LogSeverity::Info, QStringLiteral("Dec 27 16:30:00"), QStringLiteral("ntpd[1108]"),
        QStringLiteral("synchronized to 200.160.7.186, stratum 2"),
        QStringLiteral("/var/log/daemon.log"));
    add(QStringLiteral("services"), LogSeverity::Info, QStringLiteral("Dec 27 15:22:01"), QStringLiteral("seatd[742]"),
        QStringLiteral("New client connected (pid: 882, uid: 1001, gid: 1001)"),
        QStringLiteral("/var/log/daemon.log"));

    return snap;
}

} // namespace freesbee::logs
