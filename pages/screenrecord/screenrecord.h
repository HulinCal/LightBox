/**
 * 录屏主控类
 */

#ifndef SCREENRECORD_H
#define SCREENRECORD_H

/**QT header**/
#include <QFont>
#include <QLabel>
#include <QTimer>
#include <QTimer>
#include <QMutex>
#include <QDebug>
#include <QWidget>
#include <QThread>
#include <QLineEdit>
#include <QFileInfo>
#include <QDateTime>
#include <QGroupBox>
#include <QFileDialog>
#include <QHideEvent>
#include <QPaintEvent>
#include <QRadioButton>
#include <QPushButton>
#include <QCameraInfo>
#include <QMessageBox>
#include <QStandardPaths>
#include <QAudioDeviceInfo>
#include <QCameraInfo>
#include <QProcess>
#include <QDesktopServices>

#include "myglobals.h"
#include "../../drawscreen.h"
#include "muxerprocess.h"
#include "screencaptureprocess.h"
#include "audiocaptureprocess.h"

class ScreenRecord : public QWidget
{
    Q_OBJECT
public:
    explicit ScreenRecord(QWidget *parent = nullptr);
    ~ScreenRecord();

public:
    QProcess *process;

    QMutex mutex;

    //画屏幕的类
    DrawScreen *drawScreen;


    //录制区域
    QRect recordingRect;

    //录制时间
    QTimer *durationTimer;

    /*合并音视频的线程及程序*/
    QThread        muxerThread;
    MuxerProcess *muxerProcess;

    /*抓取屏幕的线程及程序*/
    QThread                    screenCaptureThread;
    ScreenCaptureProcess *screenCaptureProcess;

    /*录制声音的线程及程序*/
    QThread                    audioCaptureThread;
    AudioCaptureProcess  *audioCaptureProcess;


    /*录制持续时间*/
    QLabel *durationLabel;
    QLabel *durationTimeLabel;

    /*开始及结束录屏的按钮*/
    QPushButton *startButton;

    /*转换后的视频帧尺寸（由用户设置,宽度必须是4的整数倍）*/
    int outputWidth;
    int outputHeight;

    /*文件名称/文件类型*/
    QString outputFilename;
    QString outputFileType;

    /*********控件***********/
    //视频选项
    QGroupBox    *videoGroupbox;
    QRadioButton *videoAllScreenRadioButton;  //全屏
    QRadioButton *videoRectScreenRadioButton;//由Rect确定的区域

    //音选项
    QGroupBox    *audioGroupbox;
    QRadioButton *audioRecordAllRadioButton;        //全部录制
    QRadioButton *audioRecordMicRadioButton;           //仅麦克风声音
    QRadioButton *audioRecordSysRadioButton;      //仅系统声音
    QRadioButton *audioRecordNoRadioButton;       //不录声音

    //输出格式
    QGroupBox    *outputGroupbox;
    QRadioButton *audioMP4RadioButton;     //MP4
    QRadioButton *audioAVIRadioButton;     //AVI
    QRadioButton *audioFLVRadioButton;     //FLV
    QRadioButton *audioMP3RadioButton;    //MP3

    //视频输出路径
    QLabel          *outputDirLabel;
    QLineEdit      *outputDirEdit;
    QPushButton  *outputDirButton;
    QPushButton  *openDirButton;
    /*********控件***********/

public slots:
    void replyButtonPressed();
    void replyScreenCapturingFinished();
    void replyAudioCapturingFinished();
    void replyMuxingFinished();
    void replyTimeout();
    void replyGotRectScreen(QRect);
    void onProcessFinished(int,QProcess::ExitStatus);
    void onReadyReadStandardOutput();

signals:
    void startRecord(); //开始录屏信号
    void stopRecord(); //结束录屏信号

public:
    /**
     * @brief 打开屏幕抓取设备(gdigrab)
     * @return
     *      0 -- success,else error code
     *
     */
    int openScreenCaptureDevice();

    /**
     * @brief 打开声音抓取设备(dshow)
     * @return
     *      0 -- success,else error code
     *
     */
    int openAudioCaptureDevice();

    /*打开输出视频文件*/
    int openOutput();

    /*获取电脑内置的声音设备*/
    QString getSpeakerDeviceName();

    /*结束所有子线程*/
    void stopChildThreads();

    /*开始所有的子线程*/
    void startChildThreads();

    /*释放全局资源*/
    void releaseGlobals();

protected:
    void paintEvent(QPaintEvent *event);
};

#endif // SCREENRECORD_H
