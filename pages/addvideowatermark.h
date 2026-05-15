#ifndef ADDVIDEOWATERMARK_H
#define ADDVIDEOWATERMARK_H

#include <QWidget>
#include <QPaintEvent>
#include <QPushButton>
#include <QFileDialog>
#include <QLineEdit>
#include <QProcess>
#include <QTime>
#include <QMessageBox>
#include <QCheckBox>
#include <QDesktopServices>
#include <QUrl>

#include "../player/qplayer.h"
#include "../fontpanel.h"
#include "../globals.h"

class AddVideoWaterMark : public QWidget
{
    Q_OBJECT
public:
    explicit AddVideoWaterMark(QWidget *parent = nullptr);

    /*获取剪切画面的范围*/
    void getMarkRangeAndText(int &x,int &y,int &fontsize,QString &text);

    /*获取图片水印位置信息*/
    void getPhotoMarkRage(int &x,int &y,double &ratio);


    QString filename;//视频文件路径

    //视频宽度和长度
    int videoWidth;
    int videoHeight;

    //水印区域
    int markX;
    int markY;
    int markWidth;
    int markHeight;

    //水印内容
    QString markText;//文字
    QString photoFileName;//水印图片

    //水印状态调整
    FontPanel *fontPanel;
    FontPanel *photoPanel;//直接改了点FontPanel,偷懒了...

    QPlayer *player;//播放窗口
    QPushButton *openVideoButton;//打开视频按钮
    QCheckBox *textCheckBox;       //添加文字
    QCheckBox *photoCheckBox;    //添加图片
    QPushButton *convertButton;//转换按钮
    QLabel          *progressLabel;//显示进度

    //视频输出路径
    QLabel          *outputDirLabel;
    QLineEdit      *outputDirEdit;
    QPushButton  *outputDirButton;
    QPushButton  *openDirButton;

    QProcess *process;
    QStringList processOutput;

    QLabel *tipLabel;//用法提示
signals:

public slots:
    void onButtonPressed();
    void getMediaInfo(bool);
    void onProcessFinished(int,QProcess::ExitStatus);
    void onReadyReadStandardOutput();
    void onCheckBoxStateChanged(int);
    void onSliderValueChanged(int);
    void onColorChanged(QColor);
    void onComboBoxTextChanged(QString);
protected:
    void paintEvent(QPaintEvent *event);
};

#endif // ADDVIDEOWATERMARK_H
