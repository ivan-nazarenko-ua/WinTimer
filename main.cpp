#include "mainwindow.h"
#include "i18n.h"
#include "settingsmanager.h"

#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/icons/timer.ico"));

    // Мову ще не вибрано (перший запуск): вмикаємо українську й запам'ятовуємо її.
    QString language = SettingsManager::language();
    if (!I18n::isKnown(language))
    {
        language = QStringLiteral("uk");
        SettingsManager::setLanguage(language);
    }
    I18n::apply(language);

    MainWindow w;
    w.show();
    return a.exec();
}
