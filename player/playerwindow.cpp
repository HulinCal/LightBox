#include <QPalette>

#include "playerwindow.h"

PlayerWindow::PlayerWindow(QWidget *parent)
    : QWidget{parent}
{
    image = nullptr;

    this->setAutoFillBackground(true);

    QColor color = QColor(Qt::black);
    QPalette palette = this->palette();
    palette.setColor(QPalette::Background,color);
    this->setPalette(palette);

    showingX = showingY = 0;
}

PlayerWindow::~PlayerWindow()
{
    if (this->image != nullptr){
        delete this->image;
        this->image = nullptr;
    }
}

void PlayerWindow::setImage(QImage* img)
{
    if (img == nullptr || img->isNull())
        return;

    if (this->image == nullptr || this->image->isNull())
        this->image = new QImage(img->size(),QImage::Format_RGB888);

    *this->image = img->copy();
}

void PlayerWindow::getShowingRange()
{
    if (this->image == nullptr || this->image->isNull())
        return;

    //计算图片显示范围
    int _iw = this->image->width();
    int _ih  = this->image->height();

    if (_ih ==0 || this->height() == 0){
        showingX       = showingY        = 0;
        showingWidth = showingHeight = 0;
        return;
    }

    float _ir  = 1.0f * _iw / _ih;
    float _pr = 1.0f * this->width() / this->height();

    if (_ir >= _pr){
        showingX        = 0;
        showingWidth  = this->width();
        showingHeight = showingWidth / _ir;
        showingY        = (this->height() - showingHeight) / 2;
    }
    else{
        showingY        = 0;
        showingHeight = this->height();
        showingWidth  = showingHeight * _ir;
        showingX        = (this->width() - showingWidth) / 2;
    }
}

void PlayerWindow::paintEvent(QPaintEvent*)
{
    QPainter painter(this);

    if ((image != nullptr) && (!image->isNull())){
        getShowingRange();

        QPixmap pixmap = QPixmap::fromImage(*image);
        painter.drawPixmap(showingX,showingY,showingWidth,showingHeight,pixmap);
    }
}
