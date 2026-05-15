#include "drawscreen.h"
#include <QDesktopWidget>
DrawScreen::DrawScreen(QWidget *parent)
    : QMainWindow{parent}
{
    this->showFullScreen();
}

void DrawScreen::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setPen(QPen(Qt::red,5));

    if (!pixmap.isNull())
        painter.drawPixmap(this->rect(),pixmap);

    if (pressedPos.x() >=0 && pressedPos.y() >=0)
        painter.drawRect(QRect(pressedPos,currentPos));
}

void DrawScreen::showEvent(QShowEvent *)
{
    pressedPos = currentPos = QPoint(-1,-1);

    QScreen *screen = QGuiApplication::primaryScreen();
    //QList<QScreen*> screens =  QGuiApplication::screens();
    //QScreen *screen = screens.at(0);
    this->pixmap = screen->grabWindow(0,0,0,-1,-1);
}

void DrawScreen::mousePressEvent(QMouseEvent* event)
{
    pressedPos = releasedPos = currentPos = event->pos();

    repaint();
}

void DrawScreen::mouseReleaseEvent(QMouseEvent* event)
{
    releasedPos = event->pos();

    int _x,_y,_w,_h;
    if (releasedPos.x() > pressedPos.x()){
        _x = pressedPos.x();
        _w = releasedPos.x() - pressedPos.x();
    }
    else{
        _x = releasedPos.x();
        _w = pressedPos.x() - releasedPos.x();
    }

    if (releasedPos.y() > pressedPos.y()){
        _y = pressedPos.y();
        _h = releasedPos.y() - pressedPos.y();
    }
    else{
        _y = releasedPos.y();
        _h = pressedPos.y() - releasedPos.y();
    }

    if (_w > 0 && _h > 0)
        emit(gotRectScreen(QRect(_x,_y,_w,_h)));

    repaint();
}

void DrawScreen::mouseMoveEvent(QMouseEvent* event)
{
    currentPos = event->pos();

    repaint();
}
