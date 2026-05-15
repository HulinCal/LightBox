#include "videotoolnavigation.h"

#include <QDebug>

VideoToolNavigation::VideoToolNavigation(QWidget *parent)
    : QWidget{parent}
{
    QFont ft;
    ft.setPointSize(12);

    //录屏
    screenRecordingButton = new ToolButton("video","屏幕录像",":/images/images/toolicons/download.png",this);
    screenRecordingButton->addKey("录像");
    screenRecordingButton->addKey("屏幕");
    screenRecordingButton->addKey("屏幕录像");
    screenRecordingButton->setCheckable(true);
    screenRecordingButton->setChecked(false);
    screenRecordingButton->setAutoRaise(true);
    screenRecordingButton->setFont(ft);
    screenRecordingButton->setStyleSheet("QToolButton{background-color:rgb(240,240,240);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(10,150,250);color:white;border:1px solid rgb(10,150,255);}");
    connect(screenRecordingButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));
    buttons.push_back(screenRecordingButton);

    //视频转GIF
    video2GifButton = new ToolButton("video","视频转GIF",":/images/images/toolicons/video2gif.png",this);
    video2GifButton->addKey("视频");
    video2GifButton->addKey("GIF");
    video2GifButton->addKey("gif");
    video2GifButton->addKey("视频转GIF");
    video2GifButton->setCheckable(true);
    video2GifButton->setAutoRaise(true);
    video2GifButton->setFont(ft);
    video2GifButton->setStyleSheet("QToolButton{background-color:rgb(240,240,240);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(10,150,250);color:white;border:1px solid rgb(10,150,255);}");
    connect(video2GifButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));
    buttons.push_back(video2GifButton);

    //视频剪切
    videoCutButton = new ToolButton("video","视频剪切",":/images/images/toolicons/video-trim.png",this);
    videoCutButton->addKey("视频");
    videoCutButton->addKey("剪切");
    videoCutButton->addKey("视频剪切");
    videoCutButton->setCheckable(true);
    videoCutButton->setAutoRaise(true);
    videoCutButton->setFont(ft);
    videoCutButton->setStyleSheet("QToolButton{background-color:rgb(240,240,240);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(10,150,250);color:white;border:1px solid rgb(10,150,255);}");
    connect(videoCutButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));
    buttons.push_back(videoCutButton);

    //视频去水印
    videoRemoveWaterMarkButton = new ToolButton("video","视频去水印",":/images/images/toolicons/video-remove-watermark.png",this);
    videoRemoveWaterMarkButton->addKey("视频");
    videoRemoveWaterMarkButton->addKey("水印");
    videoRemoveWaterMarkButton->addKey("去水印");
    videoRemoveWaterMarkButton->setCheckable(true);
    videoRemoveWaterMarkButton->setAutoRaise(true);
    videoRemoveWaterMarkButton->setFont(ft);
    videoRemoveWaterMarkButton->setStyleSheet("QToolButton{background-color:rgb(240,240,240);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(10,150,250);color:white;border:1px solid rgb(10,150,255);}");
    connect(videoRemoveWaterMarkButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));
    buttons.push_back(videoRemoveWaterMarkButton);

    //视频加水印
    videoAddWaterMarkButton = new ToolButton("video","视频加水印",":/images/images/toolicons/video-add-watermark.png",this);
    videoAddWaterMarkButton->addKey("视频");
    videoAddWaterMarkButton->addKey("水印");
    videoAddWaterMarkButton->addKey("加水印");
    videoAddWaterMarkButton->setCheckable(true);
    videoAddWaterMarkButton->setAutoRaise(true);
    videoAddWaterMarkButton->setFont(ft);
    videoAddWaterMarkButton->setStyleSheet("QToolButton{background-color:rgb(240,240,240);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(10,150,250);color:white;border:1px solid rgb(10,150,255);}");
    connect(videoAddWaterMarkButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));
    buttons.push_back(videoAddWaterMarkButton);

    //视频截图
    videoSnapshotButton = new ToolButton("video","视频截图",":/images/images/toolicons/video-snapshot.png",this);
    videoSnapshotButton->setCheckable(true);
    videoSnapshotButton->setAutoRaise(true);
    videoSnapshotButton->setFont(ft);
    videoSnapshotButton->setStyleSheet("QToolButton{background-color:rgb(240,240,240);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(10,150,250);color:white;border:1px solid rgb(10,150,255);}");
    connect(videoSnapshotButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));
    buttons.push_back(videoSnapshotButton);
}

void VideoToolNavigation::onButtonClicked()
{
    QToolButton *btn = dynamic_cast<QToolButton*>(sender());

    emit(pageChanged(btn->text()));

    //改变按钮颜色
    foreach (QToolButton* b, buttons)
    {
        if (b == btn)
            b->setChecked(true);
        else
            b->setChecked(false);
    }
}

void VideoToolNavigation::paintEvent(QPaintEvent *)
{
    screenRecordingButton->setGeometry(0,0,this->width() - 8,40);
    video2GifButton->setGeometry(screenRecordingButton->geometry().left(),
                                 screenRecordingButton->geometry().bottom() + 1,
                                 screenRecordingButton->width(),
                                 screenRecordingButton->height());
    videoCutButton->setGeometry(video2GifButton->geometry().left(),
                                 video2GifButton->geometry().bottom() + 1,
                                 video2GifButton->width(),
                                 video2GifButton->height());
    videoRemoveWaterMarkButton->setGeometry(videoCutButton->geometry().left(),
                                 videoCutButton->geometry().bottom() + 1,
                                 videoCutButton->width(),
                                 videoCutButton->height());
    videoAddWaterMarkButton->setGeometry(videoRemoveWaterMarkButton->geometry().left(),
                                 videoRemoveWaterMarkButton->geometry().bottom() + 1,
                                 videoRemoveWaterMarkButton->width(),
                                 videoRemoveWaterMarkButton->height());
    videoSnapshotButton->setGeometry(videoAddWaterMarkButton->geometry().left(),
                                 videoAddWaterMarkButton->geometry().bottom() + 1,
                                 videoAddWaterMarkButton->width(),
                                 videoAddWaterMarkButton->height());
}
