#include "patchwindow.h"

PatchWindow::PatchWindow(QWidget *parent) : QWidget(parent)
{
    this->resize(100,100);
    this->setMouseTracking(true);

    this->setAttribute(Qt::WA_TranslucentBackground, true);
    this->setAttribute(Qt::WA_WState_WindowOpacitySet);
    setWindowFlags(Qt::FramelessWindowHint);

    // 方式1
    QPalette palette = QPalette();
    palette.setColor(QPalette::Background, QColor(0x00,0xFF,0x00,0x00));
    setPalette(palette);

    //this->setWindowOpacity(0.5);
    //this->setAttribute(Qt::WA_TranslucentBackground, true);

    setFocusPolicy(Qt::StrongFocus);

    mousePressed = false;
    borderWidth = 1;
    handleSize = 8;

    outerWindow = nullptr;
    innerWindow = nullptr;
}

void PatchWindow::setInnerWindow(PatchWindow* win)
{
    if (win == nullptr)
        return;

    this->innerWindow = win;
    win->outerWindow = this;

    //initialize win's geometry
    QPoint _center = this->geometry().center();
    int _width = this->width() / 4;
    int _height = this->height() / 4;
    QPoint _topLeft,_bottomRight;
    _topLeft.setX(_center.x() - _width);
    _topLeft.setY(_center.y() - _height);
    _bottomRight.setX(_center.x() + _width);
    _bottomRight.setY(_center.y() + _height);

    win->setGeometry(QRect(_topLeft,_bottomRight));
}

CursorRegion PatchWindow::getCursorRegion(QPoint pos)
{
    if (pos.x() > 0 && pos.x() < (handleSize + borderWidth) &&
        pos.y() > 0 && pos.y() < (handleSize + borderWidth)  ){
        if (this->hasFocus())
            this->setCursor(QCursor(Qt::SizeFDiagCursor));
        return CursorRegion::TOPLEFT;
    }

    if (pos.x() > (this->width() - handleSize - borderWidth) && pos.x() < this->width() &&
        pos.y() > 0 && pos.y() < (handleSize + borderWidth)  ){
        if (this->hasFocus())
            this->setCursor(QCursor(Qt::SizeBDiagCursor));
        return CursorRegion::TOPRIGHT;
    }

    if (pos.x() > (this->width() - handleSize - borderWidth) && pos.x() < this->width() &&
        pos.y() > (this->height() - handleSize - borderWidth) && pos.y() < this->height()  ){
        if (this->hasFocus())
            this->setCursor(QCursor(Qt::SizeFDiagCursor));
        return CursorRegion::BOTTOMRIGHT;
    }


    if (pos.x() > 0 && pos.x() < (handleSize + borderWidth) &&
        pos.y() > (this->height() - handleSize - borderWidth) && pos.y() < this->height()  ){
        if (this->hasFocus())
            this->setCursor(QCursor(Qt::SizeBDiagCursor));
        return CursorRegion::BOTTOMLEFT;
    }

    this->setCursor(Qt::SizeAllCursor);
    return CursorRegion::NONE;
}

void PatchWindow::mousePressEvent(QMouseEvent *event)
{
    mousePressed = true;
    previousPos = this->mapToParent(event->pos());
}

void PatchWindow::mouseReleaseEvent(QMouseEvent*)
{
    mousePressed = false;
}

void PatchWindow::mouseMoveEvent(QMouseEvent *event)
{
    CursorRegion cr = getCursorRegion(event->pos());

    if (mousePressed){
        QPoint _curPos = this->mapToParent(event->pos());
        QPoint _offPos = _curPos - previousPos;

        //move window
        QRect _curRect = this->geometry();
        QRect _moveRect(_curRect.topLeft(), _curRect.bottomRight());

        previousPos = _curPos;

        //resize window
        if (cr == CursorRegion::NONE){
            this->move(this->pos() +  _offPos);
            if (this->innerWindow != nullptr){
                this->innerWindow->move(this->innerWindow->pos() + _offPos);
            }
            if (this->outerWindow != nullptr){
                this->outerWindow->move(this->outerWindow->pos() + _offPos);
            }
        }

        if (this->innerWindow != nullptr){
            QRect _innerRect = this->innerWindow->geometry();
            if (cr == CursorRegion::TOPLEFT){
                if ((_moveRect.topLeft().x() + _offPos.x()) < (_innerRect.left() - handleSize) &&
                    (_moveRect.bottomRight().x() - _offPos.x()) > _innerRect.right() -handleSize){
                    _moveRect.setLeft(_moveRect.topLeft().x() + _offPos.x());
                    _moveRect.setRight(_moveRect.bottomRight().x() - _offPos.x());
                    _moveRect.setTop(_moveRect.topLeft().y() + _offPos.x());
                    _moveRect.setBottom(_moveRect.bottomRight().y() - _offPos.x());
                    this->setGeometry(_moveRect);
                }
            }

            if (cr == CursorRegion::TOPRIGHT){
                if ((_moveRect.topLeft().x() - _offPos.x()) < (_innerRect.left() - handleSize) &&
                    (_moveRect.bottomRight().x() + _offPos.x()) > _innerRect.right() -handleSize){
                    _moveRect.setLeft(_moveRect.topLeft().x() - _offPos.x());
                    _moveRect.setRight(_moveRect.bottomRight().x() + _offPos.x());
                    _moveRect.setTop(_moveRect.topRight().y() - _offPos.x());
                    _moveRect.setBottom(_moveRect.bottomRight().y() + _offPos.x());
                    this->setGeometry(_moveRect);
                }
            }

            if (cr == CursorRegion::BOTTOMRIGHT){
                if ((_moveRect.topLeft().x() - _offPos.x()) < (_innerRect.left() - handleSize) &&
                    (_moveRect.bottomRight().x() + _offPos.x()) > _innerRect.right() -handleSize){
                    _moveRect.setLeft(_moveRect.topLeft().x() - _offPos.x());
                    _moveRect.setRight(_moveRect.bottomRight().x() + _offPos.x());
                    _moveRect.setTop(_moveRect.topLeft().y() - _offPos.x());
                    _moveRect.setBottom(_moveRect.bottomRight().y() + _offPos.x());
                    this->setGeometry(_moveRect);
                }
            }

            if (cr == CursorRegion::BOTTOMLEFT){
                if ((_moveRect.topLeft().x() + _offPos.x()) < (_innerRect.left() - handleSize) &&
                    (_moveRect.bottomRight().x() - _offPos.x()) > _innerRect.right() -handleSize){
                    _moveRect.setLeft(_moveRect.topLeft().x() + _offPos.x());
                    _moveRect.setRight(_moveRect.bottomRight().x() - _offPos.x());
                    _moveRect.setTop(_moveRect.topRight().y() + _offPos.x());
                    _moveRect.setBottom(_moveRect.bottomRight().y() - _offPos.x());
                    this->setGeometry(_moveRect);
                }
            }
        }

        if (this->outerWindow != nullptr){
            QRect _outerRect = this->outerWindow->geometry();
            if (cr == CursorRegion::TOPLEFT){
                if ((_moveRect.topLeft().x() + _offPos.x()) > (_outerRect.left() + handleSize) &&
                    (_moveRect.bottomRight().x() - _offPos.x()) < (_outerRect.right() -handleSize) && _moveRect.width() + _offPos.x() > 30){
                    _moveRect.setLeft(_moveRect.topLeft().x() + _offPos.x());
                    _moveRect.setRight(_moveRect.bottomRight().x() - _offPos.x());
                    _moveRect.setTop(_moveRect.topLeft().y() + _offPos.x());
                    _moveRect.setBottom(_moveRect.bottomRight().y() - _offPos.x());
                    this->setGeometry(_moveRect);
                }
            }

            if (cr == CursorRegion::TOPRIGHT){
                if ((_moveRect.topLeft().x() - _offPos.x()) > (_outerRect.left() + handleSize) &&
                    (_moveRect.bottomRight().x() + _offPos.x()) < (_outerRect.right() -handleSize) && _moveRect.width() + _offPos.x() > 30){
                    _moveRect.setLeft(_moveRect.topLeft().x() - _offPos.x());
                    _moveRect.setRight(_moveRect.bottomRight().x() + _offPos.x());
                    _moveRect.setTop(_moveRect.topRight().y() - _offPos.x());
                    _moveRect.setBottom(_moveRect.bottomRight().y() + _offPos.x());
                    this->setGeometry(_moveRect);
                }
            }

            if (cr == CursorRegion::BOTTOMRIGHT){
                if ((_moveRect.topLeft().x() - _offPos.x()) > (_outerRect.left() + handleSize) &&
                    (_moveRect.bottomRight().x() + _offPos.x()) < (_outerRect.right() -handleSize) && _moveRect.width() + _offPos.x() > 30){
                    _moveRect.setLeft(_moveRect.topLeft().x() - _offPos.x());
                    _moveRect.setRight(_moveRect.bottomRight().x() + _offPos.x());
                    _moveRect.setTop(_moveRect.topLeft().y() - _offPos.x());
                    _moveRect.setBottom(_moveRect.bottomRight().y() + _offPos.x());
                    this->setGeometry(_moveRect);
                }
            }

            if (cr == CursorRegion::BOTTOMLEFT){
                if ((_moveRect.topLeft().x() + _offPos.x()) > (_outerRect.left() + handleSize) &&
                    (_moveRect.bottomRight().x() - _offPos.x()) < (_outerRect.right() -handleSize) && _moveRect.width() + _offPos.x() > 30){
                    _moveRect.setLeft(_moveRect.topLeft().x() + _offPos.x());
                    _moveRect.setRight(_moveRect.bottomRight().x() - _offPos.x());
                    _moveRect.setTop(_moveRect.topRight().y() + _offPos.x());
                    _moveRect.setBottom(_moveRect.bottomRight().y() - _offPos.x());
                    this->setGeometry(_moveRect);
                }
            }
        }
    }
}

void PatchWindow::paintEvent(QPaintEvent*)
{
    QPainter painter(this);

    /*
    //make setStyleSheet useful
    QStyleOption opt;
    opt.init(this);
    style()->drawPrimitive(QStyle::PE_Widget,&opt,&painter,this);
    */

    painter.setRenderHint(QPainter::Antialiasing);
    //painter.setBrush(QColor(0,0,0,255));
    painter.setPen(QPen(Qt::red,borderWidth,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));

    int hs = handleSize / 2;
    if (this->hasFocus()){
        painter.drawRect(borderWidth,borderWidth,handleSize,handleSize);
        painter.drawRect(this->width() - handleSize - borderWidth,borderWidth,handleSize,handleSize);
        painter.drawRect(this->width() - handleSize - borderWidth,this->height() - handleSize - borderWidth,handleSize,handleSize);
        painter.drawRect(borderWidth,this->height() - handleSize - borderWidth,handleSize,handleSize);

        painter.drawLine(QPointF(handleSize + borderWidth,hs + borderWidth),QPointF(this->width() - handleSize - borderWidth,hs + borderWidth));
        painter.drawLine(QPointF(this->width() - hs - borderWidth,handleSize + borderWidth),QPointF(this->width() - hs - borderWidth,this->height() - handleSize - borderWidth));
        painter.drawLine(QPointF(hs + borderWidth,handleSize + borderWidth),QPointF(hs + borderWidth,this->height() - handleSize - borderWidth));
        painter.drawLine(QPointF(handleSize + borderWidth,this->height() - hs - borderWidth),QPointF(this->width() - handleSize - borderWidth,this->height() - hs - borderWidth));
    }
    else{
        painter.drawLine(QPointF(hs + borderWidth,hs + borderWidth),QPointF(this->width() - hs - borderWidth,hs + borderWidth));
        painter.drawLine(QPointF(this->width() - hs - borderWidth,hs + borderWidth),QPointF(this->width() - hs - borderWidth,this->height() - hs - borderWidth));
        painter.drawLine(QPointF(hs + borderWidth,hs + borderWidth),QPointF(hs + borderWidth,this->height() - hs - borderWidth));
        painter.drawLine(QPointF(hs + borderWidth,this->height() - hs - borderWidth),QPointF(this->width() - hs - borderWidth,this->height() - hs - borderWidth));
    }
}
