#ifndef REMOVEVIDEOWATERMARK_H
#define REMOVEVIDEOWATERMARK_H

#include <QWidget>
#include <QPaintEvent>
#include <QPushButton>
#include <QFileDialog>
#include <QLineEdit>
#include <QProcess>
#include <QTime>
#include <QMessageBox>

#include "../player/qplayer.h"

class RemoveVideoWaterMark : public QWidget
{
    Q_OBJECT
public:
    explicit RemoveVideoWaterMark(QWidget *parent = nullptr);

    /*获取剪切画面的范围*/
    void getMarkRange(int &x,int &y,int &width,int &height);

    QString filename;//视频文件路径

    //视频宽度和长度
    int videoWidth;
    int videoHeight;

    //水印区域
    int markX;
    int markY;
    int markWidth;
    int markHeight;

    QPlayer *player;//播放窗口
    QPushButton *openVideoButton;//打开视频按钮
    QPushButton *convertButton;//转换按钮
    QLabel          *progressLabel;//显示进度

    //视频输出路径
    QLabel          *outputDirLabel;
    QLineEdit      *outputDirEdit;
    QPushButton  *outputDirButton;

    QProcess *process;
    QStringList processOutput;

    QLabel *tipLabel;//用法提示
signals:

public slots:
    void onButtonPressed();
    void getMediaInfo(bool);
    void onProcessFinished(int,QProcess::ExitStatus);
    void onReadyReadStandardOutput();
protected:
    void paintEvent(QPaintEvent *event);
};

#endif // REMOVEVIDEOWATERMARK_H
