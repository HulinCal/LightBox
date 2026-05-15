/*录屏实现类*/

#ifndef SCREENCAPTUREPROCESS_H
#define SCREENCAPTUREPROCESS_H

#include <QObject>
#include <QDebug>
#include <QMutex>
#include <QThread>
#include <QCoreApplication>

#include "myglobals.h"

class ScreenCaptureProcess : public QObject
{
    Q_OBJECT
public:
    explicit ScreenCaptureProcess(QObject *parent = nullptr);

    /*抓取屏幕的执行函数*/
    void captureScreen();

public:
    /*是否正在录屏幕*/
    bool capturing;

    QMutex mutex;

    /*存储接收解码后的帧*/
    AVFrame *videoFrame;

    /*存储转化成YUV的帧*/
    AVFrame *videoYUVFrame;

    /*存储YUV帧的内存,videoYUVFrame的内存指向此内存*/
    uint8_t *videoYUVBuffer;
signals:
    /*录屏结束-发生给主线程的*/
    void capturingfinished();

public slots:
    /*开始录屏*/
    void start();

    /*结束录屏*/
    void stop();

    /*释放类资源*/
    void release();
};

#endif // SCREENCAPTUREPROCESS_H
