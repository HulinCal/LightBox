#include "qplayer.h"

QPlayer::QPlayer(QWidget *parent)
    : QWidget{parent}
{
    sliderHeight = 20;
    panelHeight = 30;

    startTime = -1;
    endTime   = -1;

    //视频播放窗口
    rangeRect = new RangeRect;
    videoItem  = new QGraphicsVideoItem;
    textItem    = new TextItem(QRectF(0,0,100,30));
    pixmapItem = new QGraphicsPixmapItem;
    videoScene = new QGraphicsScene;
    videoView = new QGraphicsView(videoScene,this);
    videoView->setBackgroundBrush(QBrush(QColor(0,0,0)));
    videoView->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    videoScene->addItem(videoItem);
    videoScene->addItem(rangeRect);
    videoScene->addItem(textItem);
    videoScene->addItem(pixmapItem);

    rangeRect->setX(200);
    rangeRect->setY(80);
    rangeRect->setRect(0,0,200,200);
    rangeRect->setVisible(false);//初始不可见

    textItem->setPlainText("测试文字123abc");
    textItem->setX(200);
    textItem->setY(80);
    textItem->setEnabled(true);
    textItem->setTextInteractionFlags(Qt::TextEditorInteraction);//设置item可编辑
    //加入QGraphicsItem::ItemAcceptsInputMethod才能添加中文
    textItem->setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsFocusable | QGraphicsItem::ItemAcceptsInputMethod);
    textItem->setVisible(false);//初始不可见

    //pixmapItem->setPixmap(QPixmap("D:/a-videos/1.bmp"));
    pixmapItem->setX(0);
    pixmapItem->setY(0);
    pixmapItem->setFlags(QGraphicsItem::ItemIsMovable);
    pixmapItem->setVisible(false);//初始不可见
    pixmapItem->setCursor(QCursor(Qt::SizeAllCursor));


    //视频源
    mediaPlayer = new QMediaPlayer;
    connect(mediaPlayer,SIGNAL(stateChanged(QMediaPlayer::State)),this,SLOT(replyPlayerStateChanged(QMediaPlayer::State)));
    connect(mediaPlayer,SIGNAL(mediaStatusChanged(QMediaPlayer::MediaStatus)),this,SLOT(replyMediaStatusChanged(QMediaPlayer::MediaStatus)));
    connect(mediaPlayer, SIGNAL(error(QMediaPlayer::Error)), this, SLOT(handleMediaPlayerError(QMediaPlayer::Error)));
    mediaPlayer->setVideoOutput(videoItem);

    //旋转显示
    //qreal x = videoItem->boundingRect().width() / 2.0;
    //qreal y = videoItem->boundingRect().height() / 2.0;
    //videoItem->setTransform(QTransform().translate(x, y).rotate(10).translate(-x, -y));

    //进度条
    slider = new CustomSlider(this);
    slider->setOrientation(Qt::Horizontal);
    connect(slider,&CustomSlider::costomSliderClicked,this,&QPlayer::replySliderPressed);
    connect(slider,&CustomSlider::sliderMoved,this,&QPlayer::replySliderMoved);
    connect(slider,&CustomSlider::sliderReleased,this,&QPlayer::replySliderReleased);
    slider->setRange(0,10000);

    timer = new QTimer(this);
    timer->setInterval(500);
    connect(timer, SIGNAL(timeout()), this, SLOT(replyTimerout()));

    //视频控制面板
    controlPanel = new PlayerControlPanel(this);
    connect(controlPanel->playerButton,SIGNAL(pressed()),this,SLOT(replyButtonPressed()));
    connect(controlPanel->startTimeButton,SIGNAL(pressed()),this,SLOT(replyButtonPressed()));
    connect(controlPanel->endTimeButton,SIGNAL(pressed()),this,SLOT(replyButtonPressed()));
}

void QPlayer::initialize()
{
    if (timer->isActive())
        timer->stop();

    if (mediaPlayer->state() != QMediaPlayer::StoppedState)
        mediaPlayer->stop();

    slider->setValue(0);

    controlPanel->playerButton->setText("播放");
}

void QPlayer::start(QString name)
{
    if (name.isEmpty())
        return;

    // 重置错误状态
    mediaPlayer->stop();
    mediaPlayer->setMedia(QUrl::fromLocalFile(name));
    mediaPlayer->play();

    // 检查媒体是否加载成功
    if (mediaPlayer->error() != QMediaPlayer::NoError) {
        qDebug() << "Error setting media:" << mediaPlayer->errorString();
        return;
    }

    timer->start();
}

void QPlayer::restart()
{
    initialize();
    mediaPlayer->setMedia(mediaPlayer->currentMedia());
    mediaPlayer->play();
    timer->start();
}

void QPlayer::replyTimerout()
{
    //注：打开视频文件会有延迟，所以mediaPlayer->duration() 开始是0
    if (mediaPlayer->duration() > 0){
        int _curPos = mediaPlayer->position() * slider->maximum() / (double)mediaPlayer->duration();
        slider->setValue(_curPos);

        /*************设置当前时间******************/
        QString _showStr;
        //总时长
        qint64 _duration = mediaPlayer->duration() / 1000;
        int _hour = _duration / 3600;
        int _min  = (_duration - _hour * 3600)/ 60;
        int _sec   = _duration  - _hour * 3600 - _min * 60;

        QString _timeStr = QString("%1").arg(_hour, 2, 10, QChar('0'));
        _timeStr += ":";
        _timeStr += QString("%1").arg(_min, 2, 10, QChar('0'));
        _timeStr += ":";
        _timeStr += QString("%1").arg(_sec, 2, 10, QChar('0'));

        _showStr = _timeStr + "/";

        //当前播放位置
        _duration = mediaPlayer->position() / 1000;
        _hour = _duration / 3600;
        _min  = (_duration - _hour * 3600)/ 60;
        _sec   = _duration  - _hour * 3600 - _min * 60;

        //设置视频的总时长
        _timeStr = QString("%1").arg(_hour, 2, 10, QChar('0'));
        _timeStr += ":";
        _timeStr += QString("%1").arg(_min, 2, 10, QChar('0'));
        _timeStr += ":";
        _timeStr += QString("%1").arg(_sec, 2, 10, QChar('0'));

        _showStr += _timeStr;

        controlPanel->timeLabel->setText(_showStr);
    }
}

void QPlayer::replySliderPressed()
{
    //timer->stop();//不需要停止
    qint64 _curPos = slider->value() * mediaPlayer->duration() / (double)slider->maximum();
    mediaPlayer->setPosition(_curPos);
}

void QPlayer::replySliderReleased()
{
    timer->start();
}

void QPlayer::replySliderMoved(int value)
{
    //暂时停止计时器，在用户拖动过程中不修改slider的值
    timer->stop();

    qint64 _curPos = value * mediaPlayer->duration() / (double)slider->maximum();

    mediaPlayer->setPosition(_curPos);
}

void QPlayer::replyPlayerStateChanged(QMediaPlayer::State state)
{
    if (state == QMediaPlayer::PlayingState)
        controlPanel->playerButton->setText("暂停");

    if (state == QMediaPlayer::PausedState)
        controlPanel->playerButton->setText("播放");
}

void QPlayer::replyMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    //如果开始播放
    if (status == QMediaPlayer::BufferedMedia)
    {
        startTime = 0;
        endTime   = mediaPlayer->duration();
        controlPanel->endTimeLabel->setText(convertSecondToString(endTime / 1000));
    }

    //如果到达了文件末尾，则重新开始
    if (status == QMediaPlayer::EndOfMedia)
        restart();
}

void QPlayer::replyButtonPressed()
{
    QPushButton *_sender = dynamic_cast<QPushButton*>(sender());

    if (_sender == controlPanel->playerButton){
        QMediaPlayer::State _state = mediaPlayer->state();
        if (_state == QMediaPlayer::PlayingState)
            mediaPlayer->pause();
        if (_state == QMediaPlayer::PausedState)
            mediaPlayer->play();
    }

    if (_sender == controlPanel->startTimeButton){
        startTime = mediaPlayer->position();
        controlPanel->startTimeLabel->setText(convertSecondToString(startTime / 1000));
    }

    if (_sender == controlPanel->endTimeButton){
        endTime = mediaPlayer->position();
        controlPanel->endTimeLabel->setText(convertSecondToString(endTime / 1000));
    }
}

void QPlayer::handleMediaPlayerError(QMediaPlayer::Error error)
{
    QString errorMsg;
    switch (error) {
    case QMediaPlayer::NoError:
        errorMsg = "No Error";
        break;
    case QMediaPlayer::ResourceError:
        errorMsg = "Resource Error - Check if the video file exists and is accessible.";
        break;
    case QMediaPlayer::FormatError:
        errorMsg = "Format Error - The video format is not supported. Try installing additional codecs or converting the video to a supported format (MP4, AVI, WMV).";
        break;
    case QMediaPlayer::NetworkError:
        errorMsg = "Network Error - Check your network connection.";
        break;
    case QMediaPlayer::AccessDeniedError:
        errorMsg = "Access Denied Error - Check file permissions.";
        break;
    case QMediaPlayer::ServiceMissingError:
        errorMsg = "Service Missing Error - Media player service is not available. This might be due to missing codecs.";
        break;
    default:
        errorMsg = "Error - Error code: " + QString::number(error) + ", Description: " + mediaPlayer->errorString();
        break;
    }

    qDebug() << "MediaPlayer Error:" << errorMsg;
    QMessageBox::critical(this, "播放错误", errorMsg + "\n\n请确保视频格式支持或安装相应的解码器。");
}

void QPlayer::paintEvent(QPaintEvent*)
{
    //播放窗口
    videoView->setGeometry(0,0,this->width(),this->height() - sliderHeight - panelHeight - 2*5);
    videoScene->setSceneRect(0,0,videoView->width() - 2,videoView->height() - 2);

    videoItem->setSize(QSize(videoScene->sceneRect().width(),videoScene->sceneRect().height()));

    //rangeRect->setRect(0,0,videoItem->size().width() - 100,videoItem->size().height() - 100);

    //进度条
    slider->setGeometry(videoView->geometry().left(),
                                  videoView->geometry().bottom() + 5,
                                  videoView->width(),sliderHeight);

    //控制面板
    controlPanel->setGeometry(videoView->geometry().left(),
                                     slider->geometry().bottom(),
                                     videoView->width(),panelHeight);
}
