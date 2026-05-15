#ifndef VIDEO2GIF_H
#define VIDEO2GIF_H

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
#include <QPaintEvent>
#include <QPushButton>
#include <QMessageBox>
#include <QStandardPaths>
#include <QIntValidator>
#include <QDesktopServices>

#include "../player/qplayer.h"

class Video2Gif : public QWidget
{
    Q_OBJECT
public:
    explicit Video2Gif(QWidget *parent = nullptr);

    QString filename;//视频文件路径

    QPlayer *player;//播放窗口
    QPushButton *openVideoButton;//打开视频按钮
    QPushButton *convertButton;//转换按钮
    QLabel          *progressLabel;//显示进度

    QLabel *fpsLabel;//设置视频帧率
    QLineEdit *fpsEdit;

    QLabel *sizeLabel;//输出视频大小(仅设置宽度)
    QLineEdit *sizeEdit;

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

protected:
    void paintEvent(QPaintEvent *event);
};

#endif // VIDEO2GIF_H
