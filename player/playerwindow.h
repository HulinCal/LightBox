#ifndef PLAYERWINDOW_H
#define PLAYERWINDOW_H

#include <QImage>
#include <QWidget>
#include <QPainter>
#include <QPaintEvent>

class PlayerWindow : public QWidget
{
    Q_OBJECT
public:
    explicit PlayerWindow(QWidget *parent = nullptr);
    ~PlayerWindow();

    void setImage(QImage*);
    void getShowingRange();
public:
    QImage *image;

    int showingX;
    int showingY;
    int showingWidth;
    int showingHeight;
signals:

protected:
    void paintEvent(QPaintEvent *event);
};

#endif // PLAYERWINDOW_H
