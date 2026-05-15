#include "imageview.h"

ImageView::ImageView(QWidget *parent)
    : QWidget{parent}
{
    penWidth = 15;

    image = new QImage();

    //image->load("D:/a-videos/42.jpg");

    //设置背景色
    QPalette pal;
    pal.setColor(QPalette::Background, Qt::black);
    setAutoFillBackground(true);
    setPalette(pal);

    showingX = 0;
    showingY = 0;
    showingWidth = -1;
    showingHeight = -1;

    description = QString();

    isMousePressed = false;
    isAddWaterMark = false;
}

void ImageView::initialize()
{
    showingX = 0;
    showingY = 0;
    showingWidth = -1;
    showingHeight = -1;

    isMousePressed = false;
    isAddWaterMark = false;

    currentPoints.clear();
    allPoints.clear();
}

void ImageView::setImage(const QImage& src)
{
    *this->image = src.copy();
}

void ImageView::brushBack()
{
    if (allPoints.isEmpty())
        return;

    //清除当前一串点
    currentPoints.clear();

    //移除最后一串点
    allPoints.removeLast();

    update();
}

void ImageView::mapToImage(const QList<QPoint>& inpts,QList<QPoint>& outpts)
{
    outpts.clear();

    if (inpts.isEmpty())
        return;

    if (showingWidth < 1 || showingHeight < 1)
        return;

    if (image == nullptr || image->isNull())
        return;

    float wr = 1.0f * image->width() / showingWidth;
    float hr = 1.0f * image->height() / showingHeight;

    foreach (QPoint p, inpts)
    {
        int nx = (p.x() - showingX) * wr;
        int ny = (p.y() - showingY) * hr;

        outpts.push_back(QPoint(nx,ny));
    }
}

void ImageView::mapToView(const QList<QPoint>& inpts,QList<QPoint>& outpts)
{
    outpts.clear();

    if (inpts.isEmpty())
        return;

    if (showingWidth < 1 || showingHeight < 1)
        return;

    if (image == nullptr || image->isNull())
        return;

    float wr = 1.0f * showingWidth / image->width();
    float hr = 1.0f * showingHeight / image->height();

    foreach (QPoint p, inpts)
    {
        int nx = wr * p.x() + showingX;
        int ny = hr * p.y()  + showingY;

        outpts.push_back(QPoint(nx,ny));
    }
}

void ImageView::mapToImage(const QPoint& inpts,QPoint& outpts)
{
    if (showingWidth < 1 || showingHeight < 1)
        return;

    if (image == nullptr || image->isNull())
        return;

    float wr = 1.0f * image->width() / showingWidth;
    float hr = 1.0f * image->height() / showingHeight;

    int nx = (inpts.x() - showingX) * wr;
    int ny = (inpts.y() - showingY) * hr;

    outpts.setX(nx);
    outpts.setY(ny);
}

void ImageView::mapToView(const QPoint& inpts,QPoint& outpts)
{
    if (showingWidth < 1 || showingHeight < 1)
        return;

    if (image == nullptr || image->isNull())
        return;

    float wr = 1.0f * showingWidth / image->width();
    float hr = 1.0f * showingHeight / image->height();

    int nx = wr * inpts.x() + showingX;
    int ny = hr * inpts.y()  + showingY;

    outpts.setX(nx);
    outpts.setY(ny);
}

void ImageView::getShowingRect()
{
    if (image == nullptr || image->isNull())
    {
        showingX = 0;
        showingY = 0;
        showingWidth = -1;
        showingHeight = -1;
        return;
    }

    int _iw = image->width();
    int _ih = image->height();
    int _ww = this->width();
    int _wh = this->height();

    if (_ih == 0 || _wh == 0 || _iw == 0 || _ww == 0)
    {
        showingX = 0;
        showingY = 0;
        showingWidth = -1;
        showingHeight = -1;
        return;
    }

    float _ir = 1.0f * _iw / _ih;
    float _wr = 1.0f * _ww / _wh;

    //图片宽高比 比 窗口宽高比大
    if (_ir > _wr)
    {
        showingX = 0;
        showingWidth = this->width();
        showingHeight = this->width() / _ir;
        showingY = (this->height() - showingHeight) / 2.0f;
    }
    else
    {
        showingY = 0;
        showingHeight = this->height();
        showingWidth = this->height() * _ir;
        showingX = (this->width() - showingWidth) / 2.0;
    }
}

void ImageView::removeWaterMark(const cv::Mat& src,QList<QList<QPoint>> points)
{
    if (src.empty())
        return;

    if (showingHeight < 1 || showingWidth < 1)
        return;

    //如果没有点
    if (points.isEmpty())
        convert_mat_to_qimg(src,*this->image);

    //在图片上画图笔的宽度
    int _width = 1.0f * this->penWidth * src.cols / showingWidth;

    //创建mask
    cv::Mat _msk = cv::Mat::zeros(src.rows,src.cols,CV_8UC1);
    for (int i = 0;i < points.size();i ++)
    {
        QList<QPoint> _tmp_pts = points.at(i);

        if (_tmp_pts.isEmpty())
            continue;

        if (_tmp_pts.size() == 1)
        {
            QPoint p = _tmp_pts.at(0);
            cv::circle(_msk,cv::Point(p.x(),p.y()),_width,cv::Scalar(255),-1);
        }
        else
        {
            for (int j = 1;j < _tmp_pts.size(); j ++)
            {
                QPoint p0 = _tmp_pts.at(j - 1);
                QPoint p1 = _tmp_pts.at(j);
                cv::line(_msk,cv::Point(p0.x(),p0.y()),cv::Point(p1.x(),p1.y()),cv::Scalar(255),_width);
            }
        }
    }

    imwrite("d:/mask.bmp",_msk);

    //去除
    cv::Mat _dst;
    cv::inpaint(src,_msk,_dst,8,cv::INPAINT_NS);

    imwrite("d:/dst.bmp",_dst);

    //复制
    convert_mat_to_qimg(_dst,*image);

    update();
}

void ImageView::mousePressEvent(QMouseEvent *event)
{
    isMousePressed = true;

    currentPoints.clear();

    if (isAddWaterMark)
    {
        QPoint p;
        mapToImage(event->pos(),p);
        currentPoints.push_back(p);
    }

    update();
}

void ImageView::mouseReleaseEvent(QMouseEvent*)
{
    isMousePressed = false;

    if (isAddWaterMark)
    {
        if (!currentPoints.isEmpty())
            allPoints.push_back(currentPoints);

        emit(markRegionChanged());
    }

    update();
}

void ImageView::mouseMoveEvent(QMouseEvent *event)
{
    if (isMousePressed && isAddWaterMark)
    {
        QPoint p;
        mapToImage(event->pos(),p);
        currentPoints.push_back(p);
    }

    update();
}

void ImageView::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    if (image != nullptr && !image->isNull())
    {
        QPixmap pixmap = QPixmap::fromImage(*image);

        //每次都计算图片需要显示的区域
        getShowingRect();

        //显示图片
        if (showingWidth > 0 && showingHeight)
        {
            painter.drawPixmap(showingX,showingY,showingWidth,showingHeight,pixmap,
                                            0,0,pixmap.width(),pixmap.height());

            if (!description.isEmpty())
            {
                painter.setPen(Qt::red);
                painter.drawText(showingX + showingWidth / 2,20,description);
            }
        }

        //画出所有鼠标滑过的点
        if (!description.contains("修改后"))
        {
            QPen pen;
            pen.setWidth(penWidth);
            pen.setColor(Qt::red);

            painter.setPen(pen);

            if (!allPoints.isEmpty())
            {
                for (int i = 0;i < allPoints.size();i ++)
                {
                    QList<QPoint> _tmp = allPoints.at(i);
                    QList<QPoint> _maped_tmp;
                    mapToView(_tmp,_maped_tmp);

                    if (_maped_tmp.size() == 1)
                    {
                        painter.drawPoint(_maped_tmp.at(0));
                    }
                    else
                    {
                        for (int i = 1;i < _maped_tmp.size();i ++)
                            painter.drawLine(_maped_tmp.at(i),_maped_tmp.at(i - 1));
                    }
                }
            }

            if (!currentPoints.isEmpty())
            {
                QList<QPoint> _maped_points;
                mapToView(currentPoints,_maped_points);
                if (_maped_points.size() == 1)
                {
                    painter.drawPoint(_maped_points.at(0));
                }
                else
                {
                    for (int i = 1;i < _maped_points.size();i ++)
                        painter.drawLine(_maped_points.at(i),_maped_points.at(i - 1));
                }
            }
        }
    }
}
