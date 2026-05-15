/**
 * 可伸展的部件
 */

#ifndef EXTENSIBLEWINDOW_H
#define EXTENSIBLEWINDOW_H

#include <QDebug>
#include <QPainter>
#include <QWidget>
#include <QMouseEvent>
#include <QStyleOption>
#include <QPaintEvent>

enum CursorRegion{
    CURSORREGIN_NONE,
    CURSORREGIN_TOPLEFT,
    CURSORREGIN_TOPRIGHT,
    CURSORREGIN_BOTTOMRIGHT,
    CURSORREGIN_BOTTOMLEFT
};

class ExtensibleWindow : public QWidget
{
    Q_OBJECT
public:
    explicit ExtensibleWindow(QWidget *parent = nullptr);

    CursorRegion getCursorRegion(QPoint);

public:
    int borderWidth;
    int handleSize;

    bool mousePressed;
    QPoint previousPos;

    CursorRegion oldCursorRegion;
signals:

protected:
    void paintEvent(QPaintEvent*);
    void mousePressEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mouseMoveEvent(QMouseEvent*);
};

#endif // EXTENSIBLEWINDOW_H
