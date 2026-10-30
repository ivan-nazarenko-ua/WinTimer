#include "winsleeptimer.h"
#include <QDebug>
#include <QProcess>
#include <QStringList>
#include <QTime>
#include <QMessageBox>
#include <QSettings>
#include <windows.h>

#define TIMER_MIN_PERIOD 300
// Допустима розбіжність обчисленого часу старту системи (сек)
#define BOOT_TIME_TOLERANCE 60

WinSleepTimer::WinSleepTimer() {}

void WinSleepTimer::clearTimer()
{
    QProcess process;
    process.start("shutdown", QStringList()<<"-a");
    process.waitForFinished();
    this->forgetScheduledShutdown();
    if (this->isWarnOn){
        QMessageBox::information(NULL, "Успішно вимкнено", QString("Таймер вимкнено"));
    }
}

void WinSleepTimer::runTimer()
{    
    QTime currentTime = QTime::currentTime();
    QTime base = this->currentTime->time();
    int period = 0;
    if (this->timerMode == MODE_TIME){
        int offset = 0;
        if (base.hour() == 0 && base.minute() == 0)
        {
            base.setHMS(23, 59, 59);
            offset = 1;
        }
        period = currentTime.secsTo(base) + offset;
    }
    else if (this->timerMode == MODE_PERIOD){
        period = base.hour() * 3600 + base.minute() * 60;
    }
    QTime willBeSet = currentTime.addSecs(period);
    QDateTime shutdownAt = QDateTime::currentDateTime().addSecs(period);

    if (period < TIMER_MIN_PERIOD)
    {
        QMessageBox::critical(NULL, "Помилка!", "Лишилося менше 5 хв. Таймер не встановлено!");
        return;
    }
    QProcess process;
    process.start("shutdown", QStringList()<<"-a");
    process.waitForFinished();
    this->forgetScheduledShutdown();
    process.start("shutdown", QStringList()<<"-s"<<"-t"<<QString("%1").arg(period));
    process.waitForFinished();
    if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0)
    {
        QMessageBox::critical(NULL, "Помилка!", "Не вдалося встановити таймер вимкнення!");
        return;
    }
    this->saveScheduledShutdown(shutdownAt);
    if (this->isWarnOn){
        QMessageBox::information(NULL, "Успішно встановлено", QString("Комп'ютер буде вимкнено о ") +  willBeSet.toString("hh:mm:ss"));
    }
}

int WinSleepTimer::getTimerMode()
{
    return this->timerMode;
}

void WinSleepTimer::setModeTime()
{
    this->timerMode = MODE_TIME;
}

void WinSleepTimer::setModePeriod()
{
    this->timerMode = MODE_PERIOD;
}

void WinSleepTimer::setTimeDisplay(QTimeEdit *currentTime)
{
    this->currentTime = currentTime;
}

void WinSleepTimer::addMinutes(int minutes)
{
    QTime time = this->currentTime->time();
    this->currentTime->setTime(time.addSecs(minutes * 60));
}

void WinSleepTimer::setTime(int h, int m)
{
    h = qMax(0,qMin(h, 23));
    m = qMax(0,qMin(m, 59));
    QTime time;
    time.setHMS(h, m, 0);
    this->currentTime->setTime(time);
}

void WinSleepTimer::setWarn(bool isOn)
{
    this->isWarnOn = isOn;
}

QDateTime WinSleepTimer::getScheduledShutdown()
{
    QSettings settings("Nova30", "WinTimer");
    if (!settings.contains("shutdownAt") || !settings.contains("bootTime"))
    {
        return QDateTime();
    }
    QDateTime shutdownAt = QDateTime::fromSecsSinceEpoch(settings.value("shutdownAt").toLongLong());
    qint64 bootTime = settings.value("bootTime").toLongLong();
    // Таймер shutdown живе лише до перезавантаження, а час у минулому вже неактуальний
    if (shutdownAt <= QDateTime::currentDateTime()
        || qAbs(currentBootTime() - bootTime) > BOOT_TIME_TOLERANCE)
    {
        this->forgetScheduledShutdown();
        return QDateTime();
    }
    return shutdownAt;
}

void WinSleepTimer::saveScheduledShutdown(const QDateTime &shutdownAt)
{
    QSettings settings("Nova30", "WinTimer");
    settings.setValue("shutdownAt", shutdownAt.toSecsSinceEpoch());
    settings.setValue("bootTime", currentBootTime());
    settings.sync();
}

void WinSleepTimer::forgetScheduledShutdown()
{
    QSettings settings("Nova30", "WinTimer");
    settings.remove("shutdownAt");
    settings.remove("bootTime");
    settings.sync();
}

qint64 WinSleepTimer::currentBootTime()
{
    return QDateTime::currentSecsSinceEpoch() - qint64(GetTickCount64() / 1000);
}
