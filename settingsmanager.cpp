#include "settingsmanager.h"

#include <QSettings>

namespace {

const char *KeyWarnings = "warningsEnabled";
const char *KeyLanguage = "language";
const char *KeyShutdownAt = "shutdownAt";
const char *KeyBootTime = "bootTime";

QSettings &store()
{
    static QSettings settings("Nova30", "WinTimer");
    return settings;
}

} // namespace

bool SettingsManager::warningsEnabled()
{
    return store().value(KeyWarnings, true).toBool();
}

void SettingsManager::setWarningsEnabled(bool enabled)
{
    store().setValue(KeyWarnings, enabled);
    store().sync();
}

QString SettingsManager::language()
{
    return store().value(KeyLanguage).toString();
}

void SettingsManager::setLanguage(const QString &code)
{
    store().setValue(KeyLanguage, code);
    store().sync();
}

QDateTime SettingsManager::scheduledShutdown()
{
    if (!store().contains(KeyShutdownAt) || !store().contains(KeyBootTime))
        return QDateTime();
    return QDateTime::fromSecsSinceEpoch(store().value(KeyShutdownAt).toLongLong());
}

qint64 SettingsManager::scheduledBootTime()
{
    return store().value(KeyBootTime).toLongLong();
}

void SettingsManager::saveScheduledShutdown(const QDateTime &shutdownAt, qint64 bootTime)
{
    store().setValue(KeyShutdownAt, shutdownAt.toSecsSinceEpoch());
    store().setValue(KeyBootTime, bootTime);
    store().sync();
}

void SettingsManager::forgetScheduledShutdown()
{
    store().remove(KeyShutdownAt);
    store().remove(KeyBootTime);
    store().sync();
}
