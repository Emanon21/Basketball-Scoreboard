#include "scoreboard.h"
#include "ui_scoreboard.h"
#include <QKeyEvent>
#include <QTimer>

ScoreBoard::ScoreBoard(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ScoreBoard)
{
    ui->setupUi(this);

    seconds = ui->secondsLcd->intValue();
    minutes = ui->minutesLcd->intValue();
    quarter = ui->quarterLcd->intValue();
    shotClock = ui->shotClockLcd->intValue();

    audioOutput = new QAudioOutput(this);
    buzzer = new QMediaPlayer(this);
    buzzer->setAudioOutput(audioOutput);
    buzzer->setSource(QUrl("qrc:/sounds/buzzer.wav"));
    audioOutput->setVolume(0.5);



    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &ScoreBoard::updateTimer);

    // Connect signals to UI slots
    connect(this, &ScoreBoard::gameClockChanged, this, &ScoreBoard::updateGameClockUI);
    connect(this, &ScoreBoard::shotClockChanged, this, &ScoreBoard::updateShotClockUI);
    connect(this, &ScoreBoard::quarterChanged, this, &ScoreBoard::updateQuarterUI);
    connect(this, &ScoreBoard::shotClockZero, this, &ScoreBoard::playBuzzer);
    connect(this, &ScoreBoard::gameClockZero, this, &ScoreBoard::playBuzzer);
    connect(this, &ScoreBoard::awayTOChanged, this, &ScoreBoard::updateAwayTO);
    connect(this, &ScoreBoard::homeTOChanged, this, &ScoreBoard::updateHomeTO);

}

ScoreBoard::~ScoreBoard()
{
    delete ui;
}

void ScoreBoard::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    // away score key
    case Qt::Key_1: ui->awayScore->display(awayScore += 1); break;
    case Qt::Key_2: ui->awayScore->display(awayScore += 2); break;
    case Qt::Key_3: ui->awayScore->display(awayScore += 3); break;
    case Qt::Key_4: ui->awayScore->display(awayScore -= 1); break;

    // home score key
    case Qt::Key_Q: ui->homeScore->display(homeScore += 1); break;
    case Qt::Key_W: ui->homeScore->display(homeScore += 2); break;
    case Qt::Key_E: ui->homeScore->display(homeScore += 3); break;
    case Qt::Key_R: ui->homeScore->display(homeScore -= 1); break;

    // reset score button
    case Qt::Key_Tab:{

        ui->awayScore->display(awayScore = 0);
        ui->homeScore->display(homeScore = 0);
        quarter = 1;
        emit quarterChanged(quarter);
        break;
    }

    // time control
    case Qt::Key_A: startTimer(); break;
    case Qt::Key_S: timer->stop();break;
    case Qt::Key_G: resetTime(); break;
    case Qt::Key_D: newShotClock(); break;
    case Qt::Key_F:{
        // add 14 seconds to shot clock on offensive rebounds
        if(shotClock < 14){
            offensiveReboundShotClock();
        }

    }
    break;

    // change quarter
    case Qt::Key_Up:
            if(quarter < 4){
            quarter += 1;
            emit quarterChanged(quarter);
        }
    break;
    case Qt::Key_Down:
        if(quarter > 1){
            quarter -= 1;
            emit quarterChanged(quarter);
        }
        break;

    // change fouls
    case Qt::Key_Z:
        if(awayFouls < 5){
            ui->awayFoulsLcd->display(awayFouls += 1);
        }
        break;

    case Qt::Key_X:
        if(awayFouls > 0){
            ui->awayFoulsLcd->display(awayFouls -= 1);
        }
        break;

    case Qt::Key_C:
        if(homeFouls < 5){
            ui->homeFoulsLcd->display(homeFouls += 1);
        }
        break;

    case Qt::Key_V:
        if(homeFouls > 0){
            ui->homeFoulsLcd->display(homeFouls -= 1);
        }
        break;
    case Qt::Key_B:{
        ui->awayFoulsLcd->display(awayFouls = 0);
        ui->homeFoulsLcd->display(homeFouls = 0);
    }
    break;

    // play buzzer manually
    case Qt::Key_QuoteLeft:
        playBuzzer();
        break;

    // control Time Outs
    // away time outs
    case Qt::Key_9:
        if(awayTO > 0){
            awayTO--;
            emit awayTOChanged();
        }
        break;
    case Qt::Key_0:
        if(awayTO < 5){
            awayTO++;
            emit awayTOChanged();
        }
        break;
    // home time outs
    case Qt::Key_O:
        if(homeTO > 0){
            homeTO--;
            emit homeTOChanged();
        }
        break;
    case Qt::Key_P:
        if(homeTO < 5){
            homeTO++;
            emit homeTOChanged();
        }
        break;

    // control seconds
    case Qt::Key_Semicolon:
        if(seconds < 59){
            addSeconds();
        }
        break;
    case Qt::Key_Apostrophe:
        if(seconds > 0){
            subtractSeconds();
        }
        break;

    // control minutes
    case Qt::Key_Comma:
        addMinutes();
        break;
    case Qt::Key_Period:
        if(minutes > 0){
            subtractMinutes();
        }
        break;



    default:QWidget::keyPressEvent(event); return;
    }




}

void ScoreBoard::updateTimer()
{
    seconds--;
    shotClock--;

    if (seconds < 0) {
        seconds = 59;
        minutes--;
        if (minutes < 0) {
            minutes = 0;
            seconds = 0;
            timer->stop();
        }
    }


    if (shotClock == 0) {
        startAllowed = false;
        timer->stop();
        emit shotClockZero();
    }

    if(minutes == 0 && seconds == 0){
        emit gameClockZero();
    }

    //turn off shot clock when there is less than 24 seconds left
    if (minutes == 0 && seconds < 24){
        shotClock = 0;
        emit shotClockChanged(shotClock);
        startAllowed = true;
    }


    emit gameClockChanged(minutes, seconds);
    emit shotClockChanged(shotClock);
}

void ScoreBoard::resetTime()
{
    minutes = 10;
    seconds = 0;
    shotClock = 24;

    startAllowed = true;
    emit gameClockChanged(minutes, seconds);
    emit shotClockChanged(shotClock);
}

void ScoreBoard::offensiveReboundShotClock()
{
    shotClock = 14;
    startAllowed = true;
    emit shotClockChanged(shotClock);
}

void ScoreBoard::newShotClock()
{
    shotClock = 24;
    startAllowed = true;
    emit shotClockChanged(shotClock);
}

void ScoreBoard::startTimer()
{
    if (!startAllowed) return;
    timer->start(1000);
}

void ScoreBoard::addSeconds()
{
    seconds += 1;
    emit gameClockChanged(minutes, seconds);
}

void ScoreBoard::subtractSeconds()
{
    seconds -= 1;
    emit gameClockChanged(minutes, seconds);
}

void ScoreBoard::addMinutes()
{
    minutes += 1;
    emit gameClockChanged(minutes, seconds);
}

void ScoreBoard::subtractMinutes()
{
    minutes -= 1;
    emit gameClockChanged(minutes, seconds);
}



void ScoreBoard::updateGameClockUI(int minutes, int seconds)
{
    QString minutesStr = QString("%1").arg(minutes, 2, 10, QChar('0'));
    QString secondsStr = QString("%1").arg(seconds, 2, 10, QChar('0'));

    ui->minutesLcd->setDigitCount(2);
    ui->secondsLcd->setDigitCount(2);

    ui->minutesLcd->display(minutesStr);
    ui->secondsLcd->display(secondsStr);
}

void ScoreBoard::updateShotClockUI(int value)
{
    ui->shotClockLcd->display(value);
}

void ScoreBoard::updateQuarterUI(int value)
{
    ui->quarterLcd->display(value);
}

void ScoreBoard::playBuzzer()
{
    buzzer->play();
}

void ScoreBoard::updateAwayTO()
{
    ui->awayTimeOutLcd->display(awayTO);
}

void ScoreBoard::updateHomeTO()
{
    ui->homeTimeOutLcd->display(homeTO);
}

