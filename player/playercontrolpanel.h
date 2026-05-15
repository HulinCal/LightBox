#ifndef PLAYERCONTROLPANEL_H
#define PLAYERCONTROLPANEL_H

#include <QLabel>
#include <QWidget>
#include <QPaintEvent>
#include <QPushButton>

class PlayerControlPanel : public QWidget
{
    Q_OBJECT
public:
    explicit PlayerControlPanel(QWidget *parent = nullptr);

    QLabel               *timeLabel;
    QLabel               *startTimeLabel;
    QLabel               *endTimeLabel;
    QPushButton      *playerButton;
    QPushButton      *startTimeButton;
    QPushButton      *endTimeButton;
public slots:

signals:

protected:
    void paintEvent(QPaintEvent *event);
};

#endif // PLAYERCONTROLPANEL_H
