#ifndef TEXTITEM_H
#define TEXTITEM_H

#pragma once

#include <qgraphicsitem.h>
#include <QPointF>
#include <QMouseEvent>
#include <QGraphicsItem>
#include <QPainter>
#include <QGraphicsTextItem>
#include <QPen>
#include <QCursor>
#include <QFontMetricsF>
#include <QPainterPath>
#include <QTextCursor>
#include <QColor>
#include <QTextCursor>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSceneHoverEvent>
#include <QGraphicsView>
#include <QGraphicsScene>

class TextItem :public QGraphicsTextItem
{
public:
    explicit TextItem(const QRectF &rt,QGraphicsItem *parent = nullptr);
    ~TextItem();
    void init();

    void setRect(const QRectF &rect);
    void updateFontInfo();
    void setText(QString text);
    void changeFontSize(int);//更改字体大小
    void changeFontAlpha(int);//更改字体的透明度
    void changeFontColor(QColor);//更改字体颜色
    void changeFontFamily(QString);//更改字体family
protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)override;
    QRectF boundingRect()const override;

    int     type() const;
    virtual void focusInEvent(QFocusEvent *focusEvent)override;//焦点进入事件
    void focusOutEvent(QFocusEvent *focusEvent)override;

    void hoverEnterEvent(QGraphicsSceneHoverEvent *event);
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event);
    void hoverMoveEvent(QGraphicsSceneHoverEvent *event);
    void mousePressEvent(QGraphicsSceneMouseEvent *event)override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event)override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event)override;

    QPainterPath shape() const;

public:
    bool mousePressed;
    bool hover;

    QRectF rect;
    QString text;

    QFontMetricsF *fontMetrics;
    qreal fontWidth;
    qreal fontHeight;

    //字体family
    QString familyFile;
    QColor color;
    QFont font;
    bool focus;
};


#endif // TEXTITEM_H
