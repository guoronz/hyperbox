#include "translator.h"

#include <QCoreApplication>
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
    if (translator.load(QStringLiteral(":/i18n/hyperbox_zh_CN.qm")))
        QCoreApplication::installTranslator(&translator);
}
