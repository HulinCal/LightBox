/*音视频流合并的类，并且存储到指定视频文件中*/

#ifndef MUXERPROCESS_H
#define MUXERPROCESS_H

#include <QObject>
#include <QDebug>
#include <QMutex>
#include <QThread>
#include <QCoreApplication>

#include "myglobals.h"

class MuxerProcess : public QObject
{
    Q_OBJECT
public:
    explicit MuxerProcess(QObject *parent = nullptr);

    /*合并音视频*/
    void mux();

public:
    /*视频帧和音频帧当前播放时间,合并时需要*/
    int64_t videoCurrentPTS;
    int64_t audioCurrentPTS;

    QMutex mutex;

    /*是否正在合并音视频*/
    bool runing;

signals:
    void muxingFinished();

public slots:
    void start();
    void stop();
};

#endif // MUXERPROCESS_H
