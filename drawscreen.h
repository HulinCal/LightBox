/**
 * 可以在主屏幕上画图的类
 */

#ifndef DRAWSCREEN_H
#define DRAWSCREEN_H

#include <QDebug>
#include <QScreen>
#include <QPainter>
#include <QShowEvent>
#include <QPaintEvent>
#include <QApplication>
#include <QMouseEvent>
#include <QMainWindow>
#include <QGuiApplication>

class DrawScreen : public QMainWindow
{
    Q_OBJECT
public:
    explicit DrawScreen(QWidget *parent = nullptr);

public:
    QPixmap pixmap;

    //鼠标按下时的位置
    QPoint pressedPos;

    //鼠标释放时的位置
    QPoint releasedPos;

    //鼠标当前的位置
    QPoint currentPos;
signals:
    void gotRectScreen(QRect);

protected:
    void paintEvent(QPaintEvent*);
    void mousePressEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mouseMoveEvent(QMouseEvent*);
    void showEvent(QShowEvent*);
};

#endif // DRAWSCREEN_H
