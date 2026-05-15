#ifndef VIDEOSNAPSHOT_H
#define VIDEOSNAPSHOT_H

#include <QWidget>
#include <QPaintEvent>
#include <QPushButton>
#include <QFileDialog>
#include <QLineEdit>
#include <QProcess>
#include <QTime>
#include <QMessageBox>

#include "../player/qplayer.h"

class VideoSnapshot : public QWidget
{
    Q_OBJECT
public:
    explicit VideoSnapshot(QWidget *parent = nullptr);

    QString filename;//视频文件路径
    double fps;          //视频帧率

    QPlayer *player;//播放窗口
    QPushButton *openVideoButton;//打开视频按钮
    QPushButton *convertButton;//视频片段截图
    QPushButton *singleButton;//当前位置截图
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

#endif // VIDEOSNAPSHOT_H
