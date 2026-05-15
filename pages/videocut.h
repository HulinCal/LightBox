#ifndef VIDEOCUT_H
#define VIDEOCUT_H

#include <QFile>
#include <QTime>
#include <QLabel>
#include <QWidget>
#include <QProcess>
#include <QTime>
#include <QFileInfo>
#include <QLineEdit>
#include <QFileDialog>
#include <QGroupBox>
#include <QCheckBox>
#include <QPaintEvent>
#include <QPushButton>
#include <QMessageBox>
#include <QStandardPaths>
#include <QIntValidator>
#include <QDesktopServices>

#include "../player/qplayer.h"

class VideoCut : public QWidget
{
    Q_OBJECT
public:
    explicit VideoCut(QWidget *parent = nullptr);

    /*获取剪切画面的范围*/
    void getCutRange(int &x,int &y,int &width,int &height);

    QString filename;//视频文件路径

    //视频画面的宽度和长度
    int videoWidth;
    int videoHeight;

    QPlayer *player;//播放窗口
    QPushButton *openVideoButton;//打开视频按钮
    QPushButton *convertButton;//转换按钮
    QLabel          *progressLabel;//显示进度

    QCheckBox *checkbox;

    QLabel *widthLabel;//设置视频宽度
    QLineEdit *widthEdit;

    QLabel *heightLabel;//输出视频大小(仅设置宽度)
    QLineEdit *heightEdit;

    QLabel *xLabel;//起始x
    QLineEdit *xEdit;

    QLabel *yLabel;//起始y
    QLineEdit *yEdit;

    //视频输出路径
    QLabel          *outputDirLabel;
    QLineEdit      *outputDirEdit;
    QPushButton  *outputDirButton;
    QPushButton  *openDirButton;

    QProcess *process;
    QStringList processOutput;

signals:

public slots:
    void getMediaInfo(bool);
    void replyButtonPressed();
    void replyProcessFinished(int,QProcess::ExitStatus);
    void replyReadyReadStandardOutput();
    void onStateChanged(int);   
    void onRangeChanged();//画面剪切范围改变(响应RangeRect发出的信号)
protected:
    void paintEvent(QPaintEvent *event);
};

#endif // VIDEOCUT_H
