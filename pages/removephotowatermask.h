#ifndef REMOVEPHOTOWATERMASK_H
#define REMOVEPHOTOWATERMASK_H

#include <QLabel>
#include <QDebug>
#include <QWidget>
#include <QPushButton>
#include <QToolButton>
#include <QPaintEvent>
#include <QFileDialog>

#include "../globals.h"
#include "../imageview.h"

class RemovePhotoWaterMask : public QWidget
{
    Q_OBJECT
public:
    explicit RemovePhotoWaterMask(QWidget *parent = nullptr);

    //图片名
    QString imageFileName;

    //打开图片按钮
    QPushButton *openButton;

    //存储修改后的图片按钮
    QPushButton *saveButton;

    //放置链接
    QLabel *linkLabel;

    //用法提示
    QLabel *usageLabel;

    ImageView *leftImageView;
    ImageView *rightImageView;

    //开始涂抹按钮和后退按钮   
    QPushButton *brushButton;
    QPushButton *backButton;
signals:

public slots:
    void onButtonPressed();
    void onMarkRegionChanged();//水印区域更改了

protected:
    void paintEvent(QPaintEvent *event);
};

#endif // REMOVEPHOTOWATERMASK_H
