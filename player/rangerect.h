#ifndef RANGERECT_H
#define RANGERECT_H

#include <QObject>
#include <QDebug>
#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QStyleOption>

enum MotionDirection{
    NONE,
    LEFT,
    RIGHT,
    TOP,
    BOTTOM,
    LEFTTOP,
    LEFTBOTTOM,
    RIGHTTOP,
    RIGHTBOTTOM
};

class RangeRect : public QObject,public QGraphicsRectItem
{
    Q_OBJECT

public:
    MotionDirection motionDirection;

    RangeRect(QGraphicsItem *parent = nullptr);

    int edgeWidth;

    QRectF  currentRect;           //item当前的区域
    QPointF currentPos;//按下鼠标时，鼠标在当前窗口中的位置
    QPointF pressedPos;//鼠标按下时,鼠标在scene中的位置
    QPointF startPos;     //item在父窗口中的位置：this->pos()

public:
    MotionDirection getMotionDirection(QPointF);

signals:
    void rangeChanged();

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
};

#endif // RANGERECT_H
