#include "localplayer.h"

#include <QInputDialog>
#include <QApplication>
#include <QLocale>
#include <QTranslator>

// void LocalPlayer::onDialogAccepted()
// {
//     // ... 你的逻辑 ...
// }
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "LocalPlayer_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    LocalPlayer w;
    w.show();
    return a.exec();
}
