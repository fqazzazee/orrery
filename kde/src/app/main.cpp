// SPDX-License-Identifier: GPL-2.0-or-later
// orrery: Orrery for KDE Plasma as an app, and as the screensaver.
//
//   orrery                        the whole orrery in a window (F11: full screen)
//   orrery --settings [PAGE]      the same, open on its settings ("wallpaper",
//                                 "lock", "dream", or the menu)
//   orrery --screensaver          the screensaver, on every screen, until any input
//
// One app runs at a time: starting it again brings that window up, on the
// settings page asked for. The screensaver is its own process, started by
// orrery-idle (or the settings page's "Try it"), so it can come and go
// without the app.

#include <KAboutData>
#include <KDBusService>
#include <KLocalizedString>

#include <QApplication>
#include <QCommandLineParser>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QtWebEngineQuick>

int main(int argc, char **argv)
{
    // Before the application exists, as Qt WebEngine requires.
    QtWebEngineQuick::initialize();

    const bool screensaver = [&] {
        for (int i = 1; i < argc; ++i)
            if (qstrcmp(argv[i], "--screensaver") == 0)
                return true;
        return false;
    }();

    QApplication app(argc, argv);
    KLocalizedString::setApplicationDomain("orrery");

    // The screensaver has a name of its own, so the app and the screensaver
    // are each unique without blocking the other.
    KAboutData about(screensaver ? QStringLiteral("orrery-screensaver") : QStringLiteral("orrery"),
                     i18n("Orrery"), QStringLiteral(ORRERY_VERSION),
                     i18n("A live solar system: the planets where they really are, and the spacecraft of the space age."),
                     KAboutLicense::GPL_V2, QString(), QString(), QStringLiteral("https://github.com/fqazzazee/orrery"));
    about.setOrganizationDomain("kde.org");
    about.setDesktopFileName(QStringLiteral("org.kde.orrery"));
    KAboutData::setApplicationData(about);
    QApplication::setWindowIcon(QIcon::fromTheme(QStringLiteral("orrery")));

    QCommandLineParser parser;
    about.setupCommandLine(&parser);
    parser.addOption({QStringLiteral("screensaver"), i18n("Show the screensaver on every screen until any input.")});
    parser.addOption({QStringLiteral("settings"), i18n("Open on the settings: the menu, or one page (wallpaper, lock, dream)."), i18n("page")});
    parser.addPositionalArgument(QStringLiteral("page"), i18n("With --settings without a value: the page."), QStringLiteral("[page]"));
    // --settings alone opens the menu: let it take no value too.
    QStringList arguments = app.arguments();
    for (int i = 1; i < arguments.size(); ++i) {
        if (arguments[i] == QLatin1String("--settings") && (i + 1 == arguments.size() || arguments[i + 1].startsWith(QLatin1Char('-'))))
            arguments[i] = QStringLiteral("--settings=");
    }
    parser.process(arguments);
    about.processCommandLine(&parser);

    // A second app (or screensaver) hands its arguments to the first and leaves.
    KDBusService service(KDBusService::Unique);

    QQmlApplicationEngine engine;
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app, [] {
        QCoreApplication::exit(1);
    }, Qt::QueuedConnection);

    if (screensaver) {
        engine.loadFromModule("org.kde.orrery.app", "Screensaver");
        // Started again while showing: nothing more to do.
        return app.exec();
    }

    auto settingsPage = [&parser]() -> QVariant {
        if (!parser.isSet(QStringLiteral("settings")))
            return QVariant();
        return parser.value(QStringLiteral("settings"));
    };
    engine.setInitialProperties({{QStringLiteral("settingsPage"), settingsPage()}});
    engine.loadFromModule("org.kde.orrery.app", "AppWindow");

    QObject::connect(&service, &KDBusService::activateRequested, &app, [&engine](const QStringList &args, const QString &) {
        if (engine.rootObjects().isEmpty())
            return;
        QObject *window = engine.rootObjects().first();
        QCommandLineParser again;
        again.addOption({QStringLiteral("settings"), QString(), QStringLiteral("page")});
        QStringList list = args;
        for (int i = 1; i < list.size(); ++i) {
            if (list[i] == QLatin1String("--settings") && (i + 1 == list.size() || list[i + 1].startsWith(QLatin1Char('-'))))
                list[i] = QStringLiteral("--settings=");
        }
        again.parse(list);
        QVariant page;
        if (again.isSet(QStringLiteral("settings")))
            page = again.value(QStringLiteral("settings"));
        QMetaObject::invokeMethod(window, "activate", Q_ARG(QVariant, page));
    });

    return app.exec();
}
