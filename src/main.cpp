#include "backend/log_backend.h"
#include "logs_controller.h"

#include <freesbee/application.h>

#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QCoreApplication>
#include <QDir>
#include <QGuiApplication>
#include <QIcon>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QTranslator>

namespace {

bool loadTranslation(QTranslator &translator)
{
    const QLocale loc = QLocale::system();
    const QStringList dirs = {
        QStringLiteral(LOGS_BUILD_TRANSLATIONS),
        QStringLiteral(LOGS_INSTALL_TRANSLATIONS),
        QCoreApplication::applicationDirPath() + QStringLiteral("/translations"),
    };
    for (const QString &dir : dirs) {
        if (!QDir(dir).exists())
            continue;
        if (translator.load(loc, QStringLiteral("freesbee-logs"), QStringLiteral("_"), dir))
            return true;
    }
    return false;
}

} // namespace

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("freesbee-logs"));
    app.setApplicationVersion(QStringLiteral(LOGS_VERSION));
    app.setOrganizationName(QStringLiteral("Freesbee"));
    app.setDesktopFileName(QStringLiteral("freesbee-logs"));
    app.setWindowIcon(QIcon(QStringLiteral(":/qt/qml/Freesbee/Logs/assets/icons/freesbee-logs.svg")));

    QTranslator translator;
    if (loadTranslation(translator))
        app.installTranslator(&translator);

    app.setApplicationDisplayName(QCoreApplication::translate("main", "Logs"));

    QCommandLineParser parser;
    parser.setApplicationDescription(
        QCoreApplication::translate("main", "Inspect FreeBSD system, kernel, and Freesbee desktop logs."));
    parser.addHelpOption();
    parser.addVersionOption();

    QCommandLineOption demoOpt(
        QStringLiteral("demo"),
        QCoreApplication::translate("main", "Run with deterministic sample FreeBSD + Freesbee logs."));
    QCommandLineOption demoRestrictedOpt(
        QStringLiteral("demo-restricted"),
        QCoreApplication::translate("main", "Run sample logs with /var/log/auth.log permission restricted (0600)."));
    QCommandLineOption darkOpt(
        QStringLiteral("dark"),
        QCoreApplication::translate("main", "Start in dark mode."));
    QCommandLineOption catOpt(
        QStringLiteral("category"),
        QCoreApplication::translate("main", "Initial category: important, system, kernel, desktop, auth, or services."),
        QStringLiteral("category"),
        QStringLiteral("system"));

    parser.addOption(demoOpt);
    parser.addOption(demoRestrictedOpt);
    parser.addOption(darkOpt);
    parser.addOption(catOpt);
    parser.addPositionalArgument(
        QStringLiteral("file"),
        QCoreApplication::translate("main", "Optional local log file to inspect."));
    parser.process(app);

    const bool demoMode = parser.isSet(demoOpt);
    const bool demoRestricted = parser.isSet(demoRestrictedOpt);
    const bool startDark = parser.isSet(darkOpt);

    QString initialCat = parser.value(catOpt).trimmed().toLower();
    static const QStringList kCats = {
        QStringLiteral("important"), QStringLiteral("system"), QStringLiteral("kernel"),
        QStringLiteral("desktop"), QStringLiteral("auth"), QStringLiteral("services"),
    };
    if (!kCats.contains(initialCat))
        initialCat = QStringLiteral("system");

    const QStringList posArgs = parser.positionalArguments();
    const QString initialFile = posArgs.isEmpty() ? QString() : posArgs.first();

    auto backend = freesbee::logs::createLogBackend(demoMode, demoRestricted);
    LogsController controller(std::move(backend), startDark, initialCat, initialFile);

    QQmlApplicationEngine engine;
    Freesbee::prepareEngine(engine);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(1); },
        Qt::QueuedConnection);

    engine.setInitialProperties({{QStringLiteral("controller"), QVariant::fromValue(&controller)}});
    engine.loadFromModule(QStringLiteral("Freesbee.Logs"), QStringLiteral("Main"));

    return app.exec();
}
