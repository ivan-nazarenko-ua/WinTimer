#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // Стиль чекбокса задаємо тут, а не в .ui: Qt Creator показує віджети зі stylesheet
    // у своїй темній палітрі, і текст чекбокса в Designer стає невидимим.
    ui->cbWarnings->setStyleSheet(R"(
        QCheckBox { spacing: 12px; }
        QCheckBox::indicator {
            width: 24px;
            height: 24px;
            top: 4px;
            border: 2px solid palette(mid);
            border-radius: 5px;
            background: palette(base);
        }
        QCheckBox::indicator:hover {
            border-color: palette(highlight);
        }
        QCheckBox::indicator:checked {
            border-color: palette(highlight);
            background: palette(highlight);
            image: url(:/icons/check.svg);
        }
        QCheckBox::indicator:disabled {
            border-color: palette(dark);
            background: palette(window);
        }
    )");
    this->settings = new QSettings("Nova30", "WinTimer");
    bool isWarnOn = this->settings->value("warningsEnabled", true).toBool();
    ui->cbWarnings->setChecked(isWarnOn);
    this->timer = new WinSleepTimer();
    this->timer->setTimeDisplay(ui->timeEdit);
    this->timer->setWarn(isWarnOn);

    QDateTime scheduled = this->timer->getScheduledShutdown();
    if (scheduled.isValid())
    {
        ui->timerMode->setCurrentIndex(MODE_TIME);
        ui->timeEdit->setTime(scheduled.time());
        ui->statusbar->showMessage(QString("Вимкнення заплановано на ") + scheduled.toString("dd.MM.yyyy hh:mm:ss"));
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pbStop_clicked()
{
    this->timer->clearTimer();
    ui->statusbar->clearMessage();
}


void MainWindow::on_pbRun_clicked()
{
    this->timer->runTimer();
    QDateTime scheduled = this->timer->getScheduledShutdown();
    if (scheduled.isValid())
    {
        ui->statusbar->showMessage(QString("Вимкнення заплановано на ") + scheduled.toString("dd.MM.yyyy hh:mm:ss"));
    }
    else
    {
        ui->statusbar->clearMessage();
    }
}


void MainWindow::on_timerMode_currentChanged(int index)
{
    switch(index)
    {
    case MODE_PERIOD:
        this->timer->setModePeriod();
        break;
    case MODE_TIME:
        this->timer->setModeTime();
        break;
    default:
        break;
    }
}


void MainWindow::on_pbAdd10m_clicked()
{
    this->timer->addMinutes(10);
}


void MainWindow::on_pbAdd5m_clicked()
{
    this->timer->addMinutes(5);
}


void MainWindow::on_pbAdd1h_clicked()
{
    this->timer->addMinutes(60);
}


void MainWindow::on_pbDec5m_clicked()
{
    this->timer->addMinutes(-5);
}


void MainWindow::on_pbDec10m_clicked()
{
    this->timer->addMinutes(-10);
}


void MainWindow::on_pbDec1h_clicked()
{
    this->timer->addMinutes(-60);
}


void MainWindow::on_pbSet0800_clicked()
{
    this->timer->setTime(8,0);
}


void MainWindow::on_pbSet1000_clicked()
{
    this->timer->setTime(10,0);
}


void MainWindow::on_pbSet1200_clicked()
{
    this->timer->setTime(12,0);
}


void MainWindow::on_pbSet1400_clicked()
{
    this->timer->setTime(14,0);
}


void MainWindow::on_pbSet1600_clicked()
{
    this->timer->setTime(16,0);
}


void MainWindow::on_pbSet1800_clicked()
{
    this->timer->setTime(18,0);
}


void MainWindow::on_pbSet2000_clicked()
{
    this->timer->setTime(20,0);
}


void MainWindow::on_pbSet2200_clicked()
{
    this->timer->setTime(22,0);
}


void MainWindow::on_pbSet0000_clicked()
{
    this->timer->setTime(0,0);
}


void MainWindow::on_pbPeriod30m_clicked()
{
    this->timer->setTime(0,30);
}


void MainWindow::on_pbPeriod45m_clicked()
{
    this->timer->setTime(0,45);
}


void MainWindow::on_pbPeriod1h_clicked()
{
    this->timer->setTime(1,0);
}


void MainWindow::on_pbPeriod1h30m_clicked()
{
    this->timer->setTime(1,30);
}


void MainWindow::on_pbPeriod2h_clicked()
{
    this->timer->setTime(2,0);
}


void MainWindow::on_pbPeriodZero_clicked()
{
    this->timer->setTime(0,0);
}


void MainWindow::on_cbWarnings_clicked(bool checked)
{
    this->timer->setWarn(checked);
    this->settings->setValue("warningsEnabled", checked);
    this->settings->sync();
}

