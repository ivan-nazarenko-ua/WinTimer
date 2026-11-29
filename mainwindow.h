#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "winsleeptimer.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void changeEvent(QEvent *event) override;

private slots:
    void on_pbStop_clicked();

    void on_pbRun_clicked();

    void on_timerMode_currentChanged(int index);

    void on_pbAdd10m_clicked();

    void on_pbAdd5m_clicked();

    void on_pbAdd1h_clicked();

    void on_pbDec5m_clicked();

    void on_pbDec10m_clicked();

    void on_pbDec1h_clicked();

    void on_pbSet0800_clicked();

    void on_pbSet1000_clicked();

    void on_pbSet1200_clicked();

    void on_pbSet1400_clicked();

    void on_pbSet1600_clicked();

    void on_pbSet1800_clicked();

    void on_pbSet2000_clicked();

    void on_pbSet2200_clicked();

    void on_pbSet0000_clicked();

    void on_pbPeriod30m_clicked();

    void on_pbPeriod45m_clicked();

    void on_pbPeriod1h_clicked();

    void on_pbPeriod1h30m_clicked();

    void on_pbPeriod2h_clicked();

    void on_pbPeriodZero_clicked();

    void on_cbWarnings_clicked(bool checked);

private:
    void setupLanguageButtons();
    void markCurrentLanguage();
    // Показує в рядку стану, на коли заплановано вимкнення (або очищає його).
    void updateStatus();

    Ui::MainWindow *ui;
    WinSleepTimer *timer;
};
#endif // MAINWINDOW_H
