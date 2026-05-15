#ifndef CUSTOMSLIDER_H
#define CUSTOMSLIDER_H

#include <QSlider>

#include <QMouseEvent>

class CustomSlider : public QSlider
{  
    Q_OBJECT
public:
    explicit CustomSlider(QWidget *parent = nullptr);

signals:
    void costomSliderClicked();

public slots:
    void mousePressEvent(QMouseEvent *ev);
};

#endif // CUSTOMSLIDER_H
