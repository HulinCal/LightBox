/**
 * 图片显示窗口
 */

#ifndef IMAGEVIEW_H
#define IMAGEVIEW_H

#include <QDebug>
#include <QImage>
#include <QPainter>
#include <QPaintEvent>
#include <QWidget>
#include <QMouseEvent>

#include <opencv2/opencv.hpp>
#include <opencv2/video.hpp>

#include "globals.h"

class ImageView : public QWidget
{
    Q_OBJECT
public:
    explicit ImageView(QWidget *parent = nullptr);

    void initialize();

    void mapToImage(const QPoint& inpts,QPoint& outpts);
    void mapToView(const QPoint& inpts,QPoint& outpts);
    void mapToImage(const QList<QPoint>& inpts,QList<QPoint>& outpts);
    void mapToView(const QList<QPoint>& inpts,QList<QPoint>& outpts);

    //根据图片大小及窗口大小计算显示区域
    void getShowingRect();

    void setImage(const QImage&);

    //后退
    void brushBack();

    //移除水印
    void removeWaterMark(const cv::Mat& src,QList<QList<QPoint>> points);

    //画笔宽度
    int penWidth;

    //图片显示左上角起始点及宽度和长度
    int showingX;
    int showingY;
    int showingWidth;
    int showingHeight;

    //图片描述
    QString description;

    //显示出来的图片
    QImage *image;

    //按钮是否按下
    bool isMousePressed;

    //是否添加水印区域
    bool isAddWaterMark;

    //所有鼠标滑过的点(在image中的位置)
    QList<QList<QPoint>> allPoints;

    //鼠标每次按下后释放前滑过的点(在image中的位置)
    QList<QPoint> currentPoints;
signals:
    void markRegionChanged();//添加了新的水印区域

protected:
    void paintEvent(QPaintEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
};

#endif // IMAGEVIEW_H
