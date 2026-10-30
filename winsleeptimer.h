#ifndef WINSLEEPTIMER_H
#define WINSLEEPTIMER_H

#define MODE_TIME 0
#define MODE_PERIOD 1

#include <QTimeEdit>
#include <QDateTime>

class WinSleepTimer
{

public:
    WinSleepTimer();
    void clearTimer();
    void runTimer();
    int getTimerMode();
    void setModeTime();
    void setModePeriod();
    void setTimeDisplay(QTimeEdit *currentTime);
    void addMinutes(int minutes);
    void setTime(int h, int m);
    void setWarn(bool isOn);
    QDateTime getScheduledShutdown();
private:
    void saveScheduledShutdown(const QDateTime &shutdownAt);
    void forgetScheduledShutdown();
    static qint64 currentBootTime();
    QTimeEdit *currentTime;
    int timerMode = MODE_TIME;
    bool isWarnOn = true;
};

#endif // WINSLEEPTIMER_H
