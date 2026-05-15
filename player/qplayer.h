/**
 * 使用QMediaPlayer播放视频的类，包含基本的播放功能：
 * 暂停、定位、拖动等
 */

#ifndef QPLAYER_H
#define QPLAYER_H

#include <QTimer>
#include <QWidget>
#include <QPaintEvent>
#include <QPushButton>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QGraphicsView>
#include <QGraphicsVideoItem>
#include <QGraphicsTextItem>
#include <QGraphicsPixmapItem>
#include <QMediaMetaData>
#include <QMessageBox>

#include "../globals.h"
#include "customslider.h"
#include "playercontrolpanel.h"
#include "rangerect.h" //范围获取部件
#include "textitem.h"

class QPlayer : public QWidget
{
    Q_OBJECT
public:
    explicit QPlayer(QWidget *parent = nullptr);

    void initialize();
    void start(QString);
    void restart();

    //控件尺寸
    int sliderHeight;
    int panelHeight;

    //用户选择的开始和结束时间(毫秒)
    qint64 startTime;
    qint64 endTime;

    //媒体对象
    QMediaPlayer *mediaPlayer;

    //媒体播放窗口（视频窗口）
    QGraphicsView   *videoView;
    QGraphicsScene *videoScene;
    QGraphicsVideoItem *videoItem;//视频
    RangeRect                *rangeRect;//矩形范围
    TextItem                   *textItem;//文字
    QGraphicsPixmapItem *pixmapItem;//图片

    //视频播放进度条
    CustomSlider *slider;

    //视频控制面板
    PlayerControlPanel *controlPanel;

    //更新播放进度条的时钟
    QTimer *timer;
signals:

public slots:
    void replyButtonPressed();

    void replyTimerout();
    void replySliderPressed();
    void replySliderReleased();
    void replySliderMoved(int);

    void replyPlayerStateChanged(QMediaPlayer::State);
    void replyMediaStatusChanged(QMediaPlayer::MediaStatus);
    void handleMediaPlayerError(QMediaPlayer::Error error);

protected:
    void paintEvent(QPaintEvent *event);
};

#endif // QPLAYER_H
