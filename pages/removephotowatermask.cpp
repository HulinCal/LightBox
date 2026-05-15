#include "removephotowatermask.h"

RemovePhotoWaterMask::RemovePhotoWaterMask(QWidget *parent)
    : QWidget{parent}
{
    imageFileName = QString();

    openButton = new QPushButton("打开图片",this);
    connect(openButton,&QPushButton::pressed,this,&RemovePhotoWaterMask::onButtonPressed);

    saveButton = new QPushButton("保存图片",this);
    connect(saveButton,&QPushButton::pressed,this,&RemovePhotoWaterMask::onButtonPressed);

    linkLabel = new QLabel(this);
    linkLabel->setOpenExternalLinks(true);

    usageLabel = new QLabel("用法：点击画笔工具，然后在原图的水印上涂抹即可！点击返回按钮可返回到上一次操作的结果！",this);

    leftImageView = new ImageView(this);
    leftImageView->description = "原图";
    connect(leftImageView,SIGNAL(markRegionChanged()),this,SLOT(onMarkRegionChanged()));

    rightImageView = new ImageView(this);
    rightImageView->description = "修改后";

    brushButton = new QPushButton(this);
    connect(brushButton,&QPushButton::pressed,this,&RemovePhotoWaterMask::onButtonPressed);
    //brushButton->setText("水印");
    brushButton->setIcon(QIcon(":/images/images/brush.png"));
    brushButton->setToolTip("添加水印区域");
    brushButton->setFlat(true);

    backButton = new QPushButton(this);
    connect(backButton,&QPushButton::pressed,this,&RemovePhotoWaterMask::onButtonPressed);
    //backButton->setText("后退");
    backButton->setIcon(QIcon(":/images/images/backout.png"));
    backButton->setToolTip("后退");
    backButton->setFlat(true);
}

void RemovePhotoWaterMask::onButtonPressed()
{
    QPushButton *_sender = dynamic_cast<QPushButton*>(sender());

    //打开图片
    if (_sender == openButton)
    {
        //选择视频文件
        QString _filename = QFileDialog::getOpenFileName(this,tr("选择图片文件"),".",tr("图片格式(*.png *.bmp *.jpg *.*)"));
        QFile file(_filename);
        if(!file.open(QIODevice::ReadOnly))
        {
            this->imageFileName = QString();
            return;
        }

        this->imageFileName = _filename;
        this->linkLabel->setText("");

        QImage img(_filename);

        leftImageView->setImage(img);
        rightImageView->setImage(img);

        leftImageView->initialize();
        rightImageView->initialize();
    }

    //存储图片
    if (_sender == saveButton)
    {
        if (!this->imageFileName.isEmpty()){
            QFileInfo _fileInfo(this->imageFileName);
            saveImageFile(*rightImageView->image,FILE_DIRECTORY,_fileInfo.baseName(),_fileInfo.suffix());

            QString _info = "已保存文件:" + _fileInfo.fileName() + "  ";
            _info += "<a href=\"file:///";
            _info += FILE_DIRECTORY;
            _info +="\">";
            _info += "打开文件夹";
            linkLabel->setText(_info);
        }
        /*
        //选择视频文件
        QString _filename = QFileDialog::getOpenFileName(this,tr("选择图片文件"),".",tr("图片格式(*.png *.bmp *.jpg *.*)"));
        QFile file(_filename);
        if(!file.open(QIODevice::ReadOnly))
          return;

        QImage img(_filename);

        leftImageView->setImage(img);
        rightImageView->setImage(img);
        */
    }

    //添加水印(只对左边进行设置)
    if (_sender == brushButton)
        leftImageView->isAddWaterMark = ! leftImageView->isAddWaterMark;

    //后退（左边移除最后一串点，右边更新结果）
    if (_sender == backButton)
    {
        leftImageView->brushBack();

        onMarkRegionChanged();
    }
}

void RemovePhotoWaterMask::onMarkRegionChanged()
{
    if (leftImageView->image == nullptr || leftImageView->image->isNull())
        return;

    cv::Mat _src;
    convert_qimg_to_mat(*leftImageView->image,_src);

    rightImageView->removeWaterMark(_src,leftImageView->allPoints);
}

void RemovePhotoWaterMask::paintEvent(QPaintEvent*)
{
    openButton->setGeometry(15,5,60,30);
    saveButton->setGeometry(openButton->geometry().right() + 10,
                            openButton->geometry().top(),
                            openButton->width(),
                            openButton->height());

    backButton->setGeometry(this->width() - 40,saveButton->geometry().top(),
                            30,30);
    brushButton->setGeometry(backButton->geometry().left() - backButton->width() - 10,
                             backButton->geometry().top(),
                             backButton->width(),backButton->height());

    linkLabel->setGeometry(saveButton->geometry().right() + 5,
                            saveButton->geometry().top(),
                            backButton->geometry().left() - saveButton->geometry().right() - 5,
                            saveButton->height());

    //图片显示
    //高度减去5是openButton与leftImageView的间隔
    //减去30是usabeLabel的高度
    int _width = this->width() / 2 - 1;
    int _height = this->height() - openButton->height() - 5 - 30;

    leftImageView->setGeometry(0,openButton->geometry().bottom() + 5,
                               _width,_height);

    int _x = this->width() -  _width;
    rightImageView->setGeometry(_x,leftImageView->geometry().top(),
                                _width,_height);

    //用法
    usageLabel->setGeometry(5,this->height() - 30,this->width() - 5,30);
}
