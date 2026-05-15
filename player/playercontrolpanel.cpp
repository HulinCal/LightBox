#include "playercontrolpanel.h"

PlayerControlPanel::PlayerControlPanel(QWidget *parent)
    : QWidget{parent}
{
    playerButton = new QPushButton("播放",this);
    timeLabel = new QLabel("00:00:00/00:00:00",this);

    //选取时间的控件
    startTimeButton = new QPushButton("[",this);
    startTimeLabel = new QLabel("00:00:00",this);
    endTimeLabel = new QLabel("00:00:00",this);
    endTimeButton  = new QPushButton("]",this);

    startTimeButton->setFlat(true);
    endTimeButton->setFlat(true);
}

void PlayerControlPanel::paintEvent(QPaintEvent*)
{
    playerButton->setGeometry(0,2,2 * this->height(),this->height() - 4);

    timeLabel->setGeometry(playerButton->geometry().right() + 5,
                                            playerButton->geometry().top(),
                                            4 * this->height(),this->height() - 4);

    //开始和结束时间
    startTimeButton->setGeometry(timeLabel->geometry().right(),
                                                    timeLabel->geometry().top(),
                                             this->height()/2,this->height() - 4);
    startTimeLabel->setGeometry(startTimeButton->geometry().right() + 10,
                                            playerButton->geometry().top(),
                                            2 * this->height(),this->height() - 4);
    endTimeLabel->setGeometry(startTimeLabel->geometry().right(),
                                            playerButton->geometry().top(),
                                            2 * this->height(),this->height() - 4);
    endTimeButton->setGeometry(endTimeLabel->geometry().right(),
                                                  playerButton->geometry().top(),
                                                  this->height()/2,this->height() - 4);
}
