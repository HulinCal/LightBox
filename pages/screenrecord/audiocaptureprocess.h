#ifndef AUDIOCAPTUREPROCESS_H
#define AUDIOCAPTUREPROCESS_H

#include <QObject>
#include <QDebug>
#include <QMutex>
#include <QThread>
#include <QCoreApplication>

#include "myglobals.h"

class AudioCaptureProcess : public QObject
{
    Q_OBJECT
public:
    explicit AudioCaptureProcess(QObject *parent = nullptr);

    /*录制声音的主程序*/
    void captureAudio();

    AVFrame* AllocAudioFrame(AVCodecContext* c, int nbSamples);

public:
    /*是否正在获取声音*/
    bool capturing;

    QMutex mutex;

signals:
    /*录制声音结束-发送给主线程的*/
    void capturingfinished();

public slots:
    /*开始录屏*/
    void start();

    /*结束录屏*/
    void stop();
};

#endif // AUDIOCAPTUREPROCESS_H
