#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "i18n.h"
#include "settingsmanager.h"
#include <QDebug>
#include <QEvent>
#include <QPushButton>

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
            border-color: rgba(128, 128, 128, 0.6);
            background: palette(window);
        }
        QCheckBox::indicator:checked:disabled {
            background: rgba(128, 128, 128, 0.6);
        }
    )");
    setupLanguageButtons();
    bool isWarnOn = SettingsManager::warningsEnabled();
    ui->cbWarnings->setChecked(isWarnOn);
    this->timer = new WinSleepTimer();
    this->timer->setTimeDisplay(ui->timeEdit);
    this->timer->setWarn(isWarnOn);

    QDateTime scheduled = this->timer->getScheduledShutdown();
    if (scheduled.isValid())
    {
        ui->timerMode->setCurrentIndex(MODE_TIME);
        ui->timeEdit->setTime(scheduled.time());
    }
    updateStatus();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupLanguageButtons()
{
    // Стиль як у вікні вибору мови XGallery: прапор і назва мови вирівняні ліворуч.
    // Задається в коді з тієї ж причини, що й стиль чекбокса в конструкторі.
    const QList<QPair<QPushButton *, QString>> buttons = {
        {ui->pbLangUk, QStringLiteral("uk")},
        {ui->pbLangEn, QStringLiteral("en")},
        {ui->pbLangFr, QStringLiteral("fr")},
    };
    for (const auto &[button, code] : buttons) {
        button->setStyleSheet("QPushButton { text-align: left; padding-left: 16px; }");
        connect(button, &QPushButton::clicked, this, [this, code] {
            SettingsManager::setLanguage(code);
            I18n::apply(code); // усі вікна отримають QEvent::LanguageChange
        });
    }
    markCurrentLanguage();
}

void MainWindow::markCurrentLanguage()
{
    const QString current = I18n::current();
    ui->pbLangUk->setChecked(current == QStringLiteral("uk"));
    ui->pbLangEn->setChecked(current == QStringLiteral("en"));
    ui->pbLangFr->setChecked(current == QStringLiteral("fr"));
}

void MainWindow::updateStatus()
{
    QDateTime scheduled = this->timer->getScheduledShutdown();
    if (scheduled.isValid())
    {
        ui->statusbar->showMessage(tr("Вимкнення заплановано на %1").arg(scheduled.toString("dd.MM.yyyy hh:mm:ss")));
    }
    else
    {
        ui->statusbar->clearMessage();
    }
}

void MainWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
    {
        ui->retranslateUi(this);
        markCurrentLanguage();
        updateStatus();
    }
    QMainWindow::changeEvent(event);
}

void MainWindow::on_pbStop_clicked()
{
    this->timer->clearTimer();
    ui->statusbar->clearMessage();
}


void MainWindow::on_pbRun_clicked()
{
    this->timer->runTimer();
    updateStatus();
}


void MainWindow::on_timerMode_currentChanged(int index)
{
    // На вкладці мов керування таймером недоступне: лишаються лише вкладки й кнопки мов.
    bool isTimerTab = ui->timerMode->widget(index) != ui->tabLanguage;
    const QList<QWidget *> timerControls = {
        ui->timeEdit,
        ui->pbDec5m, ui->pbDec10m, ui->pbDec1h,
        ui->pbAdd5m, ui->pbAdd10m, ui->pbAdd1h,
        ui->cbWarnings, ui->pbStop, ui->pbRun,
    };
    for (QWidget *widget : timerControls)
    {
        widget->setEnabled(isTimerTab);
    }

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
    SettingsManager::setWarningsEnabled(checked);
}

