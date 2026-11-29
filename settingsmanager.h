#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QDateTime>
#include <QString>

// Усі налаштування програми (реєстр, HKCU\Software\Nova30\WinTimer). Кожен запис одразу
// зберігається на диск.
class SettingsManager
{
public:
    // Показувати повідомлення після встановлення чи зупинки таймера (типово так).
    static bool warningsEnabled();
    static void setWarningsEnabled(bool enabled);

    // Код мови інтерфейсу ("uk", "en", "fr"); порожній рядок — мову ще не вибрано.
    static QString language();
    static void setLanguage(const QString &code);

    // Запис про таймер, встановлений програмою: час вимкнення й час старту системи
    // (у секундах від епохи) на момент встановлення. Невалідний час — запису немає.
    static QDateTime scheduledShutdown();
    static qint64 scheduledBootTime();
    static void saveScheduledShutdown(const QDateTime &shutdownAt, qint64 bootTime);
    static void forgetScheduledShutdown();
};

#endif // SETTINGSMANAGER_H
