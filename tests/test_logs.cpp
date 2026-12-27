#include "backend/demo_backend.h"
#include "log_parsers.h"

#include <QFile>
#include <QLocale>
#include <QTemporaryDir>
#include <QTimeZone>
#include <cstdio>
#include <cstdlib>

using namespace freesbee::logs;

namespace {

int g_failures = 0;

void expect(bool cond, const char *msg)
{
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        ++g_failures;
    }
}

void testSyslogAndDmesgParsers()
{
    const QString syslogText = QStringLiteral(
        "Dec 27 16:10:00 freesbee pkg[2891]: upgraded qt6-base: 6.12.0 -> 6.12.1\n"
        "Dec 27 17:08:31 freesbee zfs: pool 'tank' capacity reached 78%\n"
        "Dec 27 17:14:09 freesbee kernel: rtw890: firmware recovery triggered after beacon timeout\n");

    const auto entries = parseSyslogLines(syslogText, QStringLiteral("system"), QStringLiteral("/var/log/messages"));
    expect(entries.size() == 3, "parseSyslogLines parses 3 entries");
    expect(entries[0].severity == LogSeverity::Error && entries[0].service == QStringLiteral("kernel"),
           "newest entry first and classified as Error");
    expect(entries[1].severity == LogSeverity::Warning && entries[1].service == QStringLiteral("zfs"),
           "zfs capacity classified as Warning");
    expect(entries[2].severity == LogSeverity::Info && entries[2].service == QStringLiteral("pkg[2891]"),
           "pkg upgrade classified as Info");

    // Benign "0 errors" must NOT trigger Error severity
    expect(classifySeverity(QStringLiteral("zfs"), QStringLiteral("scrub repaired 0B with 0 errors")) == LogSeverity::Info,
           "0 errors stays Info");

    const QString dmesgText = QStringLiteral(
        "nvd0: <Samsung SSD 990 PRO 1TB> NVMe namespace 1\n"
        "[  14.205] amdgpu0: Display Core initialized\n");
    const auto dmesgEntries = parseDmesgLines(dmesgText, QStringLiteral("/sbin/dmesg"));
    expect(dmesgEntries.size() == 2 && dmesgEntries[0].service == QStringLiteral("amdgpu0")
           && dmesgEntries[0].timestamp == QStringLiteral("+14.205s"),
           "parseDmesgLines parses bracket timestamps and driver prefixes");
}

void testSeverityWords()
{
    const QString zfs = QStringLiteral("zfs");
    expect(classifySeverity(zfs, QStringLiteral("scrub found 10 errors")) == LogSeverity::Error,
           "10 errors is an error");
    expect(classifySeverity(zfs, QStringLiteral("scrub finished with no errors")) == LogSeverity::Info,
           "no errors is not an error");
    expect(classifySeverity(zfs, QStringLiteral("No known data errors")) == LogSeverity::Info,
           "No known data errors is not an error");
    expect(classifySeverity(zfs, QStringLiteral("0 errors, then a read error")) == LogSeverity::Error,
           "a real error beside 0 errors still counts");
}

void testTimesIdsAndOrder()
{
    const QDateTime now(QDate(2027, 1, 2), QTime(10, 0), QTimeZone::utc());
    expect(parseLogTime(QStringLiteral("Jan  2 09:30:00"), now)
               == QDateTime(QDate(2027, 1, 2), QTime(9, 30), QTimeZone::utc()).toSecsSinceEpoch(),
           "BSD time this year");
    expect(parseLogTime(QStringLiteral("Dec 31 23:00:00"), now)
               == QDateTime(QDate(2026, 12, 31), QTime(23, 0), QTimeZone::utc()).toSecsSinceEpoch(),
           "a December line read in January is last year");
    expect(parseLogTime(QStringLiteral("2026-12-27T17:14:09"), now)
               == QDateTime(QDate(2026, 12, 27), QTime(17, 14, 9), QTimeZone::utc()).toSecsSinceEpoch(),
           "ISO time");
    expect(parseLogTime(QStringLiteral("boot"), now) == 0, "no time in dmesg");

    // Two sources, each newest first, with a repeated line.
    const QString older = QStringLiteral(
        "Jan  2 09:00:00 host a: same\n"
        "Jan  2 09:10:00 host a: same\n");
    QVector<LogEntry> first = parseSyslogLines(older, QStringLiteral("system"), QStringLiteral("/var/log/messages"));
    QVector<LogEntry> auth = parseSyslogLines(QStringLiteral("Jan  2 09:05:00 host sshd: login\n"),
                                              QStringLiteral("auth"), QStringLiteral("/var/log/auth.log"));
    first += auth;
    finalizeEntries(first, now);
    expect(first.size() == 3 && first[0].timestamp.endsWith(QStringLiteral("09:10:00"))
               && first[1].service == QStringLiteral("sshd") && first[2].timestamp.endsWith(QStringLiteral("09:00:00")),
           "entries from two files sorted newest first");
    expect(first[0].id != first[2].id, "repeated lines get different ids");

    // A new line arrives: the old ones keep their ids.
    QVector<LogEntry> second = parseSyslogLines(older + QStringLiteral("Jan  2 09:20:00 host a: new\n"),
                                                QStringLiteral("system"), QStringLiteral("/var/log/messages"));
    second += auth;
    finalizeEntries(second, now);
    bool kept = second.size() == 4;
    for (const LogEntry &e : first) {
        bool found = false;
        for (const LogEntry &f : second)
            found = found || (f.id == e.id && f.rawLine == e.rawLine);
        kept = kept && found;
    }
    expect(kept, "ids stay the same when a line is added");
}

void testTailReadingAndSymlinkRefusal()
{
    QTemporaryDir tmp;
    expect(tmp.isValid(), "temp dir created");

    const QString bigPath = tmp.filePath(QStringLiteral("big.log"));
    {
        QFile f(bigPath);
        expect(f.open(QIODevice::WriteOnly), "create big log");
        for (int i = 0; i < 200; ++i)
            f.write("Dec 27 12:00:00 host app: line number " + QByteArray::number(i) + "\n");
    }

    const QString tail = readTailUtf8(bigPath, 1024, true);
    expect(!tail.isEmpty() && tail.contains(QStringLiteral("line number 199")) && !tail.contains(QStringLiteral("line number 0\n")),
           "readTailUtf8 bounds read to trailing bytes");

    const QString linkPath = tmp.filePath(QStringLiteral("link.log"));
    expect(QFile::link(bigPath, linkPath), "create symlink");
    expect(readTailUtf8(linkPath, 1024, true).isEmpty(), "readTailUtf8 refuses symlink");
    expect(!isSafeLocalLogPath(linkPath), "isSafeLocalLogPath refuses symlink");
    expect(!isSafeExportPath(linkPath), "isSafeExportPath refuses existing symlink");
}

void testDemoAndSecurityBoundaries()
{
    DemoBackend fullDemo(false);
    const LogSnapshot s1 = fullDemo.query();
    expect(!s1.entries.isEmpty() && !s1.sources.value(QStringLiteral("auth")).permissionDenied,
           "DemoBackend populated");

    DemoBackend restrictedDemo(true);
    const LogSnapshot s2 = restrictedDemo.query();
    expect(s2.sources.value(QStringLiteral("auth")).permissionDenied,
           "DemoBackend restricted mode marks auth permissionDenied");

    // ANSI escape & BiDi sanitization
    const QString hostile = QStringLiteral("\x1B[31;1mERR\x1B[0m \u202Eevil\u2066iso\u2069\x07msg");
    const QString clean = sanitizeText(hostile, 128);
    expect(!clean.contains(QLatin1Char('\x1B')) && !clean.contains(QChar(0x202E))
           && !clean.contains(QChar(0x2066)) && clean.contains(QStringLiteral("ERR"))
           && clean.contains(QStringLiteral("msg")),
           "sanitizeText strips ANSI sequences, BiDi overrides/isolates, and control chars");

    // Remote URLs rejected as log/export paths
    expect(!isSafeLocalLogPath(QStringLiteral("https://evil.example/a.log")), "https rejected as log path");
    expect(!isSafeExportPath(QStringLiteral("file:///tmp/x.log")), "file:// rejected as export path");

    // External URL validation
    expect(isSafeExternalUrl(QStringLiteral("https://github.com/freesbee-desktop/logs")), "valid https allowed");
    expect(!isSafeExternalUrl(QStringLiteral("http://example.com/")), "http rejected");
    expect(!isSafeExternalUrl(QStringLiteral("javascript:alert(1)")), "javascript: rejected");
    expect(!isSafeExternalUrl(QStringLiteral("https://user:pass@example.com/")), "userinfo rejected");
}

} // namespace

int main()
{
    QLocale::setDefault(QLocale::c());

    testSyslogAndDmesgParsers();
    testSeverityWords();
    testTimesIdsAndOrder();
    testTailReadingAndSymlinkRefusal();
    testDemoAndSecurityBoundaries();

    if (g_failures > 0) {
        std::fprintf(stderr, "%d test(s) failed.\n", g_failures);
        return EXIT_FAILURE;
    }
    std::printf("All logs_core tests passed.\n");
    return EXIT_SUCCESS;
}
