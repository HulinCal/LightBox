#ifndef PLAYERSLIDER_H
#define PLAYERSLIDER_H

#include <QSlider>
#include <QMouseEvent>

class PlayerSlider : public QSlider
{
    Q_OBJECT
public:
    explicit PlayerSlider(QWidget *parent = nullptr);

public:
   bool mousePressed;

protected:
    void mousePressEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);

signals:
    void sliderPressed();
};

#endif // PLAYERSLIDER_H
