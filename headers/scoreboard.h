#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include <QMainWindow>
#include <QMediaPlayer>
#include <QAudioOutput>

QT_BEGIN_NAMESPACE
namespace Ui {
class ScoreBoard;
}
QT_END_NAMESPACE

class ScoreBoard : public QMainWindow
{
    Q_OBJECT


public:
    ScoreBoard(QWidget *parent = nullptr);
    ~ScoreBoard();

protected:
    void keyPressEvent(QKeyEvent *event) override;

signals:
    void gameClockChanged(int minutes, int seconds);
    void shotClockChanged(int value);
    void quarterChanged(int value);
    void shotClockZero();
    void gameClockZero();
    void awayTOChanged();
    void homeTOChanged();

private slots:
    void updateTimer();
    void updateGameClockUI(int minutes, int seconds);
    void updateShotClockUI(int value);
    void updateQuarterUI(int value);
    void playBuzzer();
    void updateAwayTO();
    void updateHomeTO();

private:
    Ui::ScoreBoard *ui;
    QTimer *timer;
    QMediaPlayer *buzzer;
    QAudioOutput *audioOutput;
    int minutes;
    int seconds;
    int quarter;
    int shotClock;
    int awayScore = 0;
    int homeScore = 0;
    int awayFouls = 0;
    int homeFouls = 0;
    int awayTO = 5;
    int homeTO = 5;
    bool startAllowed = true;

    void resetTime();
    void offensiveReboundShotClock();
    void newShotClock();
    void startTimer();
    void addSeconds();
    void subtractSeconds();
    void addMinutes();
    void subtractMinutes();
};
#endif // SCOREBOARD_H
