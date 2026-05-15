/**
 * 视频工具按钮，需要加入到ToolNavigationPanel中
 */

#ifndef VIDEOTOOLNAVIGATION_H
#define VIDEOTOOLNAVIGATION_H

#include <QList>
#include <QPaintEvent>
#include <QWidget>
#include <toolbutton.h>

class VideoToolNavigation : public QWidget
{
    Q_OBJECT
public:
    explicit VideoToolNavigation(QWidget *parent = nullptr);

    ToolButton              *screenRecordingButton;//录屏
    ToolButton              *video2GifButton;          //视频转GIF
    ToolButton              *videoCutButton;           //视频剪切按钮
    ToolButton              *videoRemoveWaterMarkButton;  //视频去水印
    ToolButton              *videoAddWaterMarkButton;  //视频加水印
    ToolButton              *videoSnapshotButton;  //视频截图

    QList<ToolButton*> buttons;
signals:
    void pageChanged(QString);

public slots:
    void onButtonClicked();

protected:
    void paintEvent(QPaintEvent*);
};

#endif // VIDEOTOOLNAVIGATION_H
