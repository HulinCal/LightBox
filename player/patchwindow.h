#ifndef PATCHWINDOW_H
#define PATCHWINDOW_H

#include <QDebug>
#include <QPainter>
#include <QWidget>
#include <QPalette>
#include <QMouseEvent>
#include <QStyleOption>
#include <QPaintEvent>

enum CursorRegion{
    NONE,
    TOPLEFT,
    TOPRIGHT,
    BOTTOMRIGHT,
    BOTTOMLEFT
};

class PatchWindow : public QWidget
{
    Q_OBJECT
public:
    explicit PatchWindow(QWidget *parent = nullptr);

    CursorRegion getCursorRegion(QPoint);

    void setInnerWindow(PatchWindow* win);
public:
    int borderWidth;
    int handleSize;

    bool mousePressed;
    QPoint previousPos;

    PatchWindow *outerWindow;
    PatchWindow *innerWindow;
signals:

protected:
    void paintEvent(QPaintEvent*);
    void mousePressEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mouseMoveEvent(QMouseEvent*);
};

#endif // PATCHWINDOW_H
