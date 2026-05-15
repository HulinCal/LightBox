#include "extensiblewindow.h"

ExtensibleWindow::ExtensibleWindow(QWidget *parent) : QWidget(parent)
{
    this->resize(100,30);
    this->setMouseTracking(true);
    this->setWindowOpacity(0.0);
    //this->setAttribute(Qt::WA_TranslucentBackground, true);

    setFocusPolicy(Qt::StrongFocus);

    mousePressed = false;
    borderWidth = 1;
    handleSize = 6;

    oldCursorRegion = CursorRegion::CURSORREGIN_NONE;
}

CursorRegion ExtensibleWindow::getCursorRegion(QPoint pos)
{
    //鼠标按下后不改变光标形状
    if (mousePressed)
        return oldCursorRegion;

    if (pos.x() > 0 && pos.x() < (handleSize + borderWidth) &&
        pos.y() > 0 && pos.y() < (handleSize + borderWidth)  ){
        if (this->hasFocus())
            this->setCursor(QCursor(Qt::SizeFDiagCursor));
        return CursorRegion::CURSORREGIN_TOPLEFT;
    }

    if (pos.x() > (this->width() - handleSize - borderWidth) && pos.x() < this->width() &&
        pos.y() > 0 && pos.y() < (handleSize + borderWidth)  ){
        if (this->hasFocus())
            this->setCursor(QCursor(Qt::SizeBDiagCursor));
        return CursorRegion::CURSORREGIN_TOPRIGHT;
    }

    if (pos.x() > (this->width() - handleSize - borderWidth) && pos.x() < this->width() &&
        pos.y() > (this->height() - handleSize - borderWidth) && pos.y() < this->height()  ){
        if (this->hasFocus())
            this->setCursor(QCursor(Qt::SizeFDiagCursor));
        return CursorRegion::CURSORREGIN_BOTTOMRIGHT;
    }

    if (pos.x() > 0 && pos.x() < (handleSize + borderWidth) &&
        pos.y() > (this->height() - handleSize - borderWidth) && pos.y() < this->height()  ){
        if (this->hasFocus())
            this->setCursor(QCursor(Qt::SizeBDiagCursor));
        return CursorRegion::CURSORREGIN_BOTTOMLEFT;
    }

    this->setCursor(Qt::SizeAllCursor);

    return CursorRegion::CURSORREGIN_NONE;
}

void ExtensibleWindow::mousePressEvent(QMouseEvent *event)
{
    //左键按下才有效，防止在子控件里面按下右键时调用此函数
    if (event->button() == Qt::LeftButton)
    {
        mousePressed = true;
        previousPos = this->mapToParent(event->pos());
    }
}

void ExtensibleWindow::mouseReleaseEvent(QMouseEvent*)
{
    mousePressed = false;
    oldCursorRegion = CursorRegion::CURSORREGIN_NONE;
}

void ExtensibleWindow::mouseMoveEvent(QMouseEvent *event)
{
    CursorRegion cr = getCursorRegion(event->pos());
    oldCursorRegion = cr;

    if (mousePressed){
        QPoint _curPos = this->mapToParent(event->pos());
        QPoint _offPos = _curPos - previousPos;

        //move window
        QRect _curRect = this->geometry();
        QRect _moveRect(_curRect.topLeft(), _curRect.bottomRight());

        previousPos = _curPos;

        //resize window
        if (cr == CursorRegion::CURSORREGIN_NONE)
            this->move(this->pos() +  _offPos);

        if (cr == CursorRegion::CURSORREGIN_TOPLEFT){
            if (_moveRect.left() + _offPos.x() < _moveRect.right() - 20)
                _moveRect.setLeft(_moveRect.left() + _offPos.x());

            if (_moveRect.top() + _offPos.y() < _moveRect.bottom() - 20)
                _moveRect.setTop(_moveRect.top() + _offPos.y());

            this->setGeometry(_moveRect);
        }

        if (cr == CursorRegion::CURSORREGIN_TOPRIGHT){
            if (_moveRect.right() + _offPos.x() > _moveRect.left() + 20)
                _moveRect.setRight(_moveRect.right() + _offPos.x());

            if (_moveRect.top() + _offPos.y() < _moveRect.bottom() - 20)
                _moveRect.setTop(_moveRect.top() + _offPos.y());

            this->setGeometry(_moveRect);
        }

        if (cr == CursorRegion::CURSORREGIN_BOTTOMRIGHT){
            if (_moveRect.right() + _offPos.x() > _moveRect.left() + 20)
                _moveRect.setRight(_moveRect.right() + _offPos.x());

            if (_moveRect.bottom() + _offPos.y() > _moveRect.top() + 20)
                _moveRect.setBottom(_moveRect.bottom() + _offPos.y());

            this->setGeometry(_moveRect);
        }

        if (cr == CursorRegion::CURSORREGIN_BOTTOMLEFT){
            if (_moveRect.left() + _offPos.x() < _moveRect.right() - 20)
                _moveRect.setLeft(_moveRect.left() + _offPos.x());

            if (_moveRect.bottom() + _offPos.y() > _moveRect.top() + 20)
                _moveRect.setBottom(_moveRect.bottom() + _offPos.y());

            this->setGeometry(_moveRect);
        }
    }
}

void ExtensibleWindow::paintEvent(QPaintEvent*)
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
    painter.setPen(QPen(Qt::red,borderWidth,Qt::DashLine,Qt::RoundCap,Qt::RoundJoin));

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
