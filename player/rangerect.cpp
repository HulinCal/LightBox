#include "rangerect.h"

RangeRect::RangeRect(QGraphicsItem *parent)
    :QGraphicsRectItem(parent)
{
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    //setFlag(ItemIsMovable);
    //setFlag(ItemSendsGeometryChanges);
    //setCacheMode(DeviceCoordinateCache);

    edgeWidth = 5;
    currentPos = QPointF(0,0);
    pressedPos = QPointF(0,0);
    startPos = QPointF(0,0);

    motionDirection = MotionDirection::NONE;
}

MotionDirection RangeRect::getMotionDirection(QPointF pos)
{
    if (pos.x() < edgeWidth && pos.y() < edgeWidth)
        return MotionDirection::LEFTTOP;
    if ((pos.x() > rect().width() - edgeWidth) && pos.y() < edgeWidth)
        return MotionDirection::RIGHTTOP;
    if ((pos.x() > rect().width() - edgeWidth) && (pos.y() >rect().height() - edgeWidth))
        return MotionDirection::RIGHTBOTTOM;
    if ((pos.x() < edgeWidth) && (pos.y() >rect().height() - edgeWidth))
        return MotionDirection::LEFTBOTTOM;

    if (pos.x() < edgeWidth &&
        pos.y() < rect().height() - edgeWidth &&
        pos.y() > edgeWidth)
        return MotionDirection::LEFT;

    if (pos.x() >  this->rect().width() - edgeWidth &&
        pos.y() < rect().height() - edgeWidth &&
        pos.y() > edgeWidth)
        return MotionDirection::RIGHT;

    if (pos.y() < edgeWidth &&
        pos.x() < rect().width() - edgeWidth &&
        pos.x() > edgeWidth)
        return MotionDirection::TOP;

    if (pos.y() > rect().height() -  edgeWidth &&
        pos.x() < rect().width() - edgeWidth &&
        pos.x() > edgeWidth)
        return MotionDirection::BOTTOM;

    return MotionDirection::NONE;
}

void RangeRect::paint(QPainter *painter, const QStyleOptionGraphicsItem*, QWidget *)
{
    painter->setPen(QPen(Qt::red,edgeWidth));
    painter->drawRect(0,0,this->rect().width(),this->rect().height());

    /*
    painter->setPen(Qt::NoPen);
    painter->setBrush(Qt::darkGray);
    painter->drawEllipse(-7, -7, 20, 20);

    QRadialGradient gradient(-3, -3, 10);
    if (option->state & QStyle::State_Sunken) {
        gradient.setCenter(3, 3);
        gradient.setFocalPoint(3, 3);
        gradient.setColorAt(1, QColor(Qt::yellow).lighter(120));
        gradient.setColorAt(0, QColor(Qt::darkYellow).lighter(120));
    } else {
        gradient.setColorAt(0, Qt::yellow);
        gradient.setColorAt(1, Qt::darkYellow);
    }
    painter->setBrush(gradient);

    painter->setPen(QPen(Qt::black, 0));
    painter->drawEllipse(-10, -10, 20, 20);
    */
}

QVariant RangeRect::itemChange(QGraphicsItem::GraphicsItemChange change, const QVariant &value)
{
    if (change == QGraphicsItem::ItemSelectedChange && scene())
        prepareGeometryChange();

    return QGraphicsItem::itemChange(change, value);
}

void RangeRect::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    QPointF _pos = event->pos();
    QPointF _scenePos = event->scenePos();

    currentPos = _pos;
    pressedPos = _scenePos;
    startPos = this->pos();

    currentRect = this->rect();

    //根据鼠标所处位置，改变光标
    motionDirection = getMotionDirection(_pos);

    if (motionDirection == MotionDirection::RIGHT ||
        motionDirection == MotionDirection::LEFT     )
        this->setCursor(Qt::SizeHorCursor);
    if (motionDirection == MotionDirection::TOP ||
        motionDirection == MotionDirection::BOTTOM)
        this->setCursor(Qt::SizeVerCursor);
    if (motionDirection == MotionDirection::RIGHTTOP ||
        motionDirection == MotionDirection::LEFTBOTTOM)
        this->setCursor(Qt::SizeBDiagCursor);
    if (motionDirection == MotionDirection::LEFTTOP ||
        motionDirection == MotionDirection::RIGHTBOTTOM)
        this->setCursor(Qt::SizeFDiagCursor);

    if (motionDirection == MotionDirection::NONE)
    {
        this->setCursor(Qt::SizeAllCursor);
        setFlag(ItemIsMovable);
    }

    //update();
    QGraphicsItem::mousePressEvent(event);
}

void RangeRect::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    setFlag(ItemIsMovable,false);
    setCursor(Qt::ArrowCursor);

    update();
    QGraphicsItem::mouseReleaseEvent(event);
}

void RangeRect::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    //QPointF _pos = event->pos();
    QPointF _scenePos = event->scenePos();

    QPointF _offset =  _scenePos - pressedPos;

    if (motionDirection == MotionDirection::RIGHT)
        setRect(currentRect.adjusted(0,0,_offset.x(),0));

    if (motionDirection == MotionDirection::BOTTOM)
        setRect(currentRect.adjusted(0,0,0,_offset.y()));

    if (motionDirection == MotionDirection::RIGHTBOTTOM)
        setRect(currentRect.adjusted(0,0,_offset.x(),_offset.y()));

    emit(rangeChanged());

    //update();
    QGraphicsItem::mouseMoveEvent(event);
}
