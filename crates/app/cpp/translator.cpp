#include "translator.h"

#include <QCoreApplication>
#include <QDebug>
#include <QLocale>
#include <QTranslator>

void hyperbox_app_install_translator()
{
    const QString forced = qEnvironmentVariable("HYPERBOX_LANGUAGE");
    const bool chinese = forced.isEmpty()
        ? QLocale::system().name().startsWith(QLatin1String("zh"))
        : forced.startsWith(QLatin1String("zh"));
    if (!chinese)
        return;
    // Lives for the whole process: QCoreApplication does not take ownership.
    static QTranslator translator;
    // cxx-qt places qrc_resources under the QML module prefix, so the
    // translation may live at either path depending on the build setup.
    const QStringList candidates = {
        QStringLiteral(":/qt/qml/Hyperbox/i18n/hyperbox_zh_CN.qm"),
        QStringLiteral(":/i18n/hyperbox_zh_CN.qm"),
    };
    for (const QString &path : candidates) {
        if (translator.load(path)) {
            QCoreApplication::installTranslator(&translator);
            qInfo() << "hyperbox: Chinese translation loaded from" << path;
            return;
        }
    }
    qWarning() << "hyperbox: Chinese translation not found in resources";
}
