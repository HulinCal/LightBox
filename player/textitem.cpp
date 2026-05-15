#include "TextItem.h"
#include <QDebug>

TextItem::TextItem(const QRectF & rt, QGraphicsItem *parent)
    :QGraphicsTextItem(parent)
{
    rect = rt;
    hover = false;

    familyFile = "SimSun";

    init();
}

TextItem::~TextItem()
{
    if (fontMetrics != NULL) {
        delete fontMetrics;
        fontMetrics = NULL;
    }
}

void TextItem::init()
{
    mousePressed = false;
    fontMetrics = NULL;

    text = QString();
    color = QColor(255, 0, 0,255);
    font = QFont(familyFile, 20);
    focus = false;
    setFont(font);

    setDefaultTextColor(color);//设置默认文本颜色
    setEnabled(true);
    setTextInteractionFlags(Qt::TextEditorInteraction);//设置item可编辑
    setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsFocusable);
}

void TextItem::paint(QPainter * painter, const QStyleOptionGraphicsItem * option, QWidget * widget)
{
    painter->save();//保存painter初始状态

    painter->setPen(QPen(QBrush(color), 2, Qt::SolidLine));
    //当选择该item时，背景颜色变为白色透明
    //if (isSelected())
   //    painter->setBrush(QColor(240, 240, 240, 0));//颜色是rgb 240 240 240 透明度为60
    //else
     //  painter->setBrush(QColor(240, 240, 240, 0));//颜色是rgb 240 240 240 透明度为60

    //设置背景透明
    painter->setBrush(QColor(200, 200, 200, 0));

    painter->setFont(font);
    painter->setRenderHint(QPainter::Antialiasing, true);//防止出现锯齿现象（反锯齿绘制）
    //painter->drawRect(boundingRect());//画框
    QString text = toPlainText();
    setText(text);//更新文本框长度

    painter->restore();//恢复painter状态
    QGraphicsTextItem::paint(painter, option, widget);
}

QRectF TextItem::boundingRect() const
{
    //qreal labelwidth = 50;
    return QRectF(rect.x(), rect.y(), rect.width(), rect.height());
}

//类对象可调用此函数实现自定义编辑框大小
void TextItem::setRect(const QRectF & rect)
{
    this->rect = rect;
}

//计算fontWidth,fontHeight给自定义的boundingRect使用，同时为QGraphicsTextItem设置font和plainTex
void TextItem::updateFontInfo()
{
    if (this->text.isEmpty())
        return;

    if (Q_NULLPTR != fontMetrics)
        delete fontMetrics;

    fontMetrics = new QFontMetricsF(this->font);
    fontWidth = fontMetrics->width(text);
    fontHeight = fontMetrics->height();

    //当输入文字大于文本框时
    qreal adjust = 6;//为了能看到光标
    if ((fontWidth+adjust) != boundingRect().width() )
    {
        this->setRect(QRectF(boundingRect().x(), boundingRect().y(), fontWidth + adjust,boundingRect().height()));

        this->setFont(font);
        this->setPlainText(text);

        //当更新文本框后，光标的位置设置，文本的末尾
        QTextCursor cursor = this->textCursor();
        cursor.movePosition(QTextCursor::End, QTextCursor::MoveAnchor, 1);
        this->setTextCursor(cursor);
    }

    //当输入文字小于文本框时
    adjust = 5;
    if ((fontHeight +adjust) != boundingRect().height())
    {
        this->setFont(font);
        this->setPlainText(text);
        this->setRect(QRectF(boundingRect().x(), boundingRect().y(), boundingRect().width(), fontHeight + adjust));
    }
}

void TextItem::setText(QString text)
{
    this->text = text;
    updateFontInfo();
}

void TextItem::changeFontSize(int size)
{
    this->font.setPixelSize(size);
    updateFontInfo();
}

void TextItem::changeFontFamily(QString name)
{
    this->font.setFamily(name);
    updateFontInfo();
}

void TextItem::changeFontAlpha(int alpha)
{
    this->color.setAlpha(alpha);

    setDefaultTextColor(this->color);

    update();
}

void TextItem::changeFontColor(QColor c)
{
    this->color.setRed(c.red());
    this->color.setGreen(c.green());
    this->color.setBlue(c.blue());

    setDefaultTextColor(this->color);

    update();
}

//设置自定义的TextItem的类型
int TextItem::type() const
{
    return UserType + 5;
}

//获取焦点事件
void TextItem::focusInEvent(QFocusEvent *focusEvent)
{
    //qDebug()<<"********** focus in *************";
    setTextInteractionFlags(Qt::TextEditorInteraction);
    QGraphicsTextItem::focusInEvent(focusEvent);
}

//失去焦点事件
void TextItem::focusOutEvent(QFocusEvent *focusEvent)
{
    //qDebug()<<"focus out";
    //setTextInteractionFlags(Qt::NoTextInteraction);
    QGraphicsTextItem::focusOutEvent(focusEvent);
    mousePressed = false;
}

void TextItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsTextItem::mousePressEvent(event);

    //当点击右键时，去除可编辑功能（因为会奔溃）
    if (event->button() == Qt::LeftButton)
        this->setTextInteractionFlags(Qt::TextEditorInteraction);
    else if (event->button() == Qt::RightButton) {
        this->setTextInteractionFlags(Qt::NoTextInteraction);
    }

    if (!mousePressed)
    {
        QTextCursor cursor = this->textCursor();
        cursor.select(QTextCursor::Document);//选中文本
        this->setTextCursor(cursor);
        mousePressed = true;
    }
}

void TextItem::mouseReleaseEvent(QGraphicsSceneMouseEvent * event)
{
    QGraphicsTextItem::mouseReleaseEvent(event);
    Q_UNUSED(event);
}

void TextItem::mouseMoveEvent(QGraphicsSceneMouseEvent * event)
{
    QGraphicsTextItem::mouseMoveEvent(event);
}

void TextItem::hoverEnterEvent(QGraphicsSceneHoverEvent*)
{
    hover = true;
}

void TextItem::hoverLeaveEvent(QGraphicsSceneHoverEvent*)
{
    hover = false;
}

void TextItem::hoverMoveEvent(QGraphicsSceneHoverEvent* event)
{
    QPointF _pos = event->pos();
    this->boundingRect();
    if (hover)
    {
        /*//四个顶点
        if (_pos.x() > 0 && _pos.x() < 3 && _pos.y() > 0 && _pos.y() < 3  )
            this->setCursor(QCursor(Qt::SizeFDiagCursor));
        else if (_pos.x() > rect.width() - 3 && _pos.x() < rect.width() &&_pos.y() > 0 && _pos.y() < 3)
            this->setCursor(QCursor(Qt::SizeBDiagCursor));
        else if (_pos.x() > rect.width() - 3 && _pos.x() < rect.width() && _pos.y() > (rect.height() - 3) && _pos.y() < rect.height())
            this->setCursor(QCursor(Qt::SizeFDiagCursor));
        else if (_pos.x() > 0 && _pos.x() < 3 && _pos.y() > rect.height() - 3 && _pos.y() < rect.height())
            this->setCursor(QCursor(Qt::SizeBDiagCursor));
        else
            this->setCursor(QCursor(Qt::ArrowCursor));
        */

       if (_pos.x() < 3 || _pos.x() > rect.width() - 3 || _pos.y() < 3 || _pos.y() > rect.height() - 3)
            this->setCursor(QCursor(Qt::SizeAllCursor));
       else
           this->setCursor(QCursor(Qt::ArrowCursor));
    }
    else
        this->setCursor(QCursor(Qt::ArrowCursor));
}

QPainterPath TextItem::shape() const
{
    QPainterPath path;
    path.addRect(boundingRect());
    return path;
}

