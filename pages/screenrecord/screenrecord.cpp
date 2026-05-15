#include "screenrecord.h"

static int check_sample_fmt(const AVCodec *codec, enum AVSampleFormat sample_fmt)
{
    const enum AVSampleFormat *p = codec->sample_fmts;

    while (*p != AV_SAMPLE_FMT_NONE) {
        if (*p == sample_fmt)
            return 1;
        p++;
    }
    return 0;
}

ScreenRecord::ScreenRecord(QWidget *parent)
    : QWidget{parent}
{
    process = new QProcess(this);
    process->setProcessChannelMode(QProcess::MergedChannels);
    connect(process,SIGNAL(finished(int,QProcess::ExitStatus)),this,SLOT(onProcessFinished(int,QProcess::ExitStatus)));
    connect(process,&QProcess::readyReadStandardOutput,this,&ScreenRecord::onReadyReadStandardOutput);

    recordingRect = QRect(0,0,0,0);

    //用于确定抓取范围的类
    drawScreen = new DrawScreen;
    connect(drawScreen,&DrawScreen::gotRectScreen,this,&ScreenRecord::replyGotRectScreen);
    //初始后马上隐藏
    drawScreen->hide();

    //桌面路径
    QString _desktop_dir = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    outputFilename = "out";
    outputFileType  = "mp4";

    QFont ft;
    ft.setPointSize(14);

    /************控件*******************/
    //视频选项
    videoGroupbox                   = new QGroupBox("视频选项",this);
    videoGroupbox->setStyleSheet("QGroupBox{border:1px solid rgb(10,150,250);background-color:rgb(250,250,250);border-radius:5px;font-family:楷体;font:18px;margin-top:1ex;}"
                                                "QGroupBox:title{subcontrol-position:top center;subcontrol-origin:margin;}");
    videoAllScreenRadioButton   = new QRadioButton("全屏录制");     //全屏   
    videoRectScreenRadioButton = new QRadioButton("区域录制");      //由Rect确定的区域
    //videoRectScreenRadioButton->setEnabled(false);
    videoAllScreenRadioButton->setChecked(true);
    videoRectScreenRadioButton->setChecked(false);
    videoAllScreenRadioButton->setParent(videoGroupbox);
    videoRectScreenRadioButton->setParent(videoGroupbox);
    connect(videoAllScreenRadioButton,SIGNAL(pressed()),this,SLOT(replyButtonPressed()));
    connect(videoRectScreenRadioButton,SIGNAL(pressed()),this,SLOT(replyButtonPressed()));

    //音频选项
    audioGroupbox                   = new QGroupBox("音频选项",this);
    audioGroupbox->setStyleSheet("QGroupBox{border:1px solid rgb(10,150,250);background-color:rgb(250,250,250);border-radius:5px;font-family:楷体;font:18px;margin-top:1ex;}"
                                                "QGroupBox:title{subcontrol-position:top center;subcontrol-origin:margin;}");
    audioRecordAllRadioButton  = new QRadioButton("全部录制");
    audioRecordMicRadioButton = new QRadioButton("仅麦克风声音");
    audioRecordSysRadioButton = new QRadioButton("仅系统声音");
    audioRecordNoRadioButton  = new QRadioButton("不录制声音");
    audioRecordAllRadioButton->setParent(audioGroupbox);
    audioRecordMicRadioButton->setParent(audioGroupbox);
    audioRecordSysRadioButton->setParent(audioGroupbox);
    audioRecordNoRadioButton->setParent(audioGroupbox);
    audioRecordMicRadioButton->setChecked(true);
    audioRecordAllRadioButton->setEnabled(false);
    audioRecordSysRadioButton->setEnabled(false);
    audioRecordNoRadioButton->setEnabled(false);


    //输出
    outputGroupbox                   = new QGroupBox("输出格式",this);
    outputGroupbox->setStyleSheet("QGroupBox{border:1px solid rgb(10,150,250);background-color:rgb(250,250,250);border-radius:5px;font-family:楷体;font:18px;margin-top:1ex;}"
                                                  "QGroupBox:title{subcontrol-position:top center;subcontrol-origin:margin;}");
    audioMP4RadioButton  = new QRadioButton("MP4");
    audioAVIRadioButton = new QRadioButton("AVI");
    audioFLVRadioButton = new QRadioButton("FLV");
    audioMP3RadioButton  = new QRadioButton("MP3");
    audioMP4RadioButton->setParent(outputGroupbox);
    audioAVIRadioButton->setParent(outputGroupbox);
    audioFLVRadioButton->setParent(outputGroupbox);
    audioMP3RadioButton->setParent(outputGroupbox);
    audioMP4RadioButton->setChecked(true);
    audioAVIRadioButton->setEnabled(false);
    audioFLVRadioButton->setEnabled(false);
    audioMP3RadioButton->setEnabled(false);

    durationTimer = new QTimer(this);
    connect(durationTimer,SIGNAL(timeout()),this,SLOT(replyTimeout()));

    /*录制持续时间*/
    durationLabel = new QLabel("持续时间：",this);
    ft.setPointSize(11);
    durationLabel->setFont(ft);

    durationTimeLabel = new QLabel("00:00:00",this);
    ft.setPointSize(20);
    durationTimeLabel->setFont(ft);
    durationTimeLabel->setStyleSheet("color:blue;");

    //开始/停止录制按钮
    startButton = new QPushButton("开始录制",this);
    ft.setPointSize(12);
    startButton->setFont(ft);
    connect(startButton,&QPushButton::pressed,this,&ScreenRecord::replyButtonPressed);
    startButton->setStyleSheet("QPushButton{border:1px  groove rgb(10,150,250);"
                               "border-radius:4px;background-color:rgb(10,150,255);"
                               "color:white;}"
                               "QPushButton:hover{background-color:rgb(0,100,200);}"
                               );

    //视频输出路径
    outputDirLabel = new QLabel("输出路径:",this);
    ft.setPointSize(11);
    outputDirLabel->setFont(ft);
    //outputDirLabel->setStyleSheet("background-color:rgb(255,0,0);");

    outputDirEdit = new QLineEdit(this);
    ft.setPointSize(10);
    outputDirEdit->setFont(ft);
    outputDirEdit->setEnabled(false);
    outputDirEdit->setStyleSheet("color:rgb(100,100,100);"
                                              "border:1px  groove gray;border-radius:4px;"
                                              "background-color:rgb(250,250,250);");
    //outputDirEdit->setText(_desktop_dir);
    outputDirEdit->setText(FILE_DIRECTORY);

    outputDirButton = new QPushButton("更改目录",this);
    ft.setPointSize(12);
    outputDirButton->setFont(ft);
    outputDirButton->setStyleSheet("QPushButton{border:1px  groove gray;border-radius:4px;}"
                                                 "QPushButton:hover{border:0px;background-color:rgb(10,150,250);color:white;}"
                                                 );
    connect(outputDirButton,&QPushButton::pressed,this,&ScreenRecord::replyButtonPressed);

    //打开路径按钮
    openDirButton = new QPushButton("打开路径",this);
    openDirButton->setFont(ft);
    openDirButton->setStyleSheet("QPushButton{border:1px  groove gray;border-radius:4px;}"
                                 "QPushButton:hover{border:0px;background-color:rgb(10,150,250);color:white;}"
                                 );
    connect(openDirButton,SIGNAL(pressed()),this,SLOT(replyButtonPressed()));

    /************控件*******************/

    screenCapturing = false;
    audioCapturing = false;
    muxing = false;

    /*关联抓取屏幕的程序类和线程*/
    screenCaptureProcess = new ScreenCaptureProcess;                //不能指定父类（父类是加入的线程）
    screenCaptureProcess->moveToThread(&screenCaptureThread);//加入到指定线程运行
    connect(&screenCaptureThread, &QThread::finished, screenCaptureProcess, &QObject::deleteLater);   //线程结束时释放
    connect(this, &ScreenRecord::startRecord, screenCaptureProcess, &ScreenCaptureProcess::start);      //开始录屏
    connect(this, &ScreenRecord::stopRecord, screenCaptureProcess, &ScreenCaptureProcess::stop);      //结束录屏
    connect(screenCaptureProcess, &ScreenCaptureProcess::capturingfinished,this, &ScreenRecord::replyScreenCapturingFinished); //结束录屏

    /*录制声音的程序类和线程*/
    audioCaptureProcess = new AudioCaptureProcess;                //不能指定父类（父类是加入的线程）
    audioCaptureProcess->moveToThread(&audioCaptureThread);//加入到指定线程运行
    connect(&audioCaptureThread, &QThread::finished, audioCaptureProcess, &QObject::deleteLater);   //线程结束时释放
    connect(this, &ScreenRecord::startRecord, audioCaptureProcess, &AudioCaptureProcess::start);      //开始录屏
    connect(this, &ScreenRecord::stopRecord, audioCaptureProcess, &AudioCaptureProcess::stop);      //结束录屏
    connect(audioCaptureProcess, &AudioCaptureProcess::capturingfinished,this, &ScreenRecord::replyAudioCapturingFinished); //结束录屏


    /*合并音视频的程序类和线程*/
    muxerProcess = new MuxerProcess;
    muxerProcess->moveToThread(&muxerThread);
    connect(&muxerThread, &QThread::finished, muxerProcess, &QObject::deleteLater);
    connect(this, &ScreenRecord::startRecord,muxerProcess, &MuxerProcess::start);
    connect(this, &ScreenRecord::stopRecord, muxerProcess, &MuxerProcess::stop);      //结束录屏
    connect(muxerProcess, &MuxerProcess::muxingFinished,this, &ScreenRecord::replyMuxingFinished); //结束录屏

    //connect(this, &ScreenRecord::stopRecord, screenCaptureProcess, &ScreenCaptureProcess::stop);

    /*初始化FFMPEG
    av_register_all();
    avdevice_register_all(); //初始化设备
    avcodec_register_all();
    */

    videoSourceCodec            = NULL;
    videoSourceCodecContext  = NULL;
    videoSourceFormatContext = NULL;
    videoSwsContext     = NULL;

    outputWidth  = 1920;
    outputHeight = 1080;
}

void ScreenRecord::paintEvent(QPaintEvent*)
{
    //视频选项
    videoGroupbox->setGeometry(20,30,this->width()/4,this->height() / 2);
    videoAllScreenRadioButton->setGeometry(20,50,videoGroupbox->width() - 20,30);
    videoRectScreenRadioButton->setGeometry(videoAllScreenRadioButton->geometry().left(),
                                                                 videoAllScreenRadioButton->geometry().bottom() + 20,
                                                                 videoAllScreenRadioButton->width(),
                                                                 videoAllScreenRadioButton->height());

    //音频选项
    audioGroupbox->setGeometry(videoGroupbox->geometry().right() + this->width() / 2 - 3*videoGroupbox->width() / 2 - 20,
                                               videoGroupbox->geometry().top(),
                                               videoGroupbox->width(),
                                               videoGroupbox->height());
    audioRecordAllRadioButton->setGeometry(20,50,audioGroupbox->width() - 20,30);
    audioRecordMicRadioButton->setGeometry(audioRecordAllRadioButton->geometry().left(),
                                            audioRecordAllRadioButton->geometry().bottom() + 20,
                                            audioRecordAllRadioButton->width(),
                                            audioRecordAllRadioButton->height());
    audioRecordSysRadioButton->setGeometry(audioRecordMicRadioButton->geometry().left(),
                                           audioRecordMicRadioButton->geometry().bottom() + 20,
                                           audioRecordMicRadioButton->width(),
                                           audioRecordMicRadioButton->height());
    audioRecordNoRadioButton->setGeometry(audioRecordSysRadioButton->geometry().left(),
                                           audioRecordSysRadioButton->geometry().bottom() + 20,
                                           audioRecordSysRadioButton->width(),
                                           audioRecordSysRadioButton->height());

    //输出格式
    outputGroupbox->setGeometry(this->width() - videoGroupbox->width() - 20,
                                                videoGroupbox->geometry().top(),
                                                videoGroupbox->width(),
                                                videoGroupbox->height());
    audioMP4RadioButton->setGeometry(20,50,outputGroupbox->width() - 20,30);
    audioFLVRadioButton->setGeometry(audioMP4RadioButton->geometry().left(),
                                           audioMP4RadioButton->geometry().bottom() + 20,
                                           audioMP4RadioButton->width(),
                                           audioMP4RadioButton->height());
    audioAVIRadioButton->setGeometry( audioFLVRadioButton->geometry().left(),
                                      audioFLVRadioButton->geometry().bottom() + 20,
                                      audioFLVRadioButton->width(),
                                      audioFLVRadioButton->height());
    audioMP3RadioButton->setGeometry(audioAVIRadioButton->geometry().left(),
                                     audioAVIRadioButton->geometry().bottom() + 20,
                                     audioAVIRadioButton->width(),
                                     audioAVIRadioButton->height());

    //持续时间
    durationLabel->setGeometry(50,4*this->height()/6,80,30);
    durationTimeLabel->setGeometry(durationLabel->geometry().right() + 10,
                                                    durationLabel->geometry().top(),this->width() / 2,30);

    //视频输出label
    outputDirLabel->setGeometry(50,5*this->height()/6,80,30);

    //视频输出edit
    outputDirEdit->setGeometry(outputDirLabel->geometry().right() + 10,
                                            outputDirLabel->geometry().top(),
                                            this->width() / 2,
                                            outputDirLabel->height()
                                            );
   //更改输出路径按钮
    outputDirButton->setGeometry(outputDirEdit->geometry().right() + 20,
                                                outputDirEdit->geometry().top(),
                                                100,
                                                outputDirEdit->height());


    //打开输出路径按钮
    openDirButton->setGeometry(outputDirButton->geometry().right() + 5,
                               outputDirButton->geometry().top(),
                               outputDirButton->width(),
                               outputDirButton->height());

    //开始/结束按钮
    startButton->setGeometry(outputDirButton->geometry().left(),
                                         durationLabel->geometry().top()-5,100,40);
}

ScreenRecord::~ScreenRecord()
{
}

void ScreenRecord::replyScreenCapturingFinished()
{
    qDebug()<<"replyScreenCapturingFinished";
    mutex.lock();

    screenCapturing = false;

    //子程序全部停止后再设置recording为false及清理资源
    if (recording && !screenCapturing && !audioCapturing && !muxing){
        recording = false;
        qDebug()<<"在replyScreenCapturingFinished（）清理资源";


        av_write_trailer(outputFormatContext);

        /*释放全局资源*/
        releaseGlobals();

    }

    mutex.unlock();
}

void ScreenRecord::replyAudioCapturingFinished()
{
    qDebug()<<"replyAudioCapturingFinished";
    mutex.lock();
    audioCapturing = false;

    //子程序全部停止后再设置recording为false及清理资源
    if (recording && !screenCapturing && !audioCapturing && !muxing){
        qDebug()<<"在replyAudioCapturingFinished()";

        recording = false;

        av_write_trailer(outputFormatContext);

        /*释放全局资源*/
        releaseGlobals();        
    }

    mutex.unlock();
}

void ScreenRecord::replyMuxingFinished()
{
    mutex.lock();

    qDebug()<<"replyMuxingFinished";
    muxing = false;

    //子程序全部停止后再设置recording为false及清理资源
    if (recording && !screenCapturing && !muxing && !audioCapturing){
        qDebug()<<"clean resource in replyMuxingFinished()11";

        recording = false;

        av_write_trailer(outputFormatContext);
        qDebug()<<"clean resource in replyMuxingFinished()22";

        /*释放全局资源*/
        releaseGlobals();
    }

    mutex.unlock();
}

void ScreenRecord::replyTimeout()
{
}

void ScreenRecord::replyGotRectScreen(QRect rect)
{
    this->recordingRect = rect;

    drawScreen->hide();

    emit(this->startButton->pressed());
}

void ScreenRecord::replyButtonPressed()
{
    QAbstractButton *_src = dynamic_cast<QAbstractButton*>(sender());
    if (_src == nullptr)
        return;

    //开始录制
    if (_src == startButton){
        if (recording){
            qDebug()<<"停止录制";
            //结束录屏
            if (process->isOpen()){
                process->write("q");
                process->terminate();
            }

            startButton->setText("开始");
            startButton->setText("开始录制");
            startButton->setStyleSheet("QPushButton{border:1px  groove rgb(10,150,250);"
                                                   "border-radius:4px;background-color:rgb(10,150,255);"
                                                   "color:white;}"
                                                   "QPushButton:hover{background-color:rgb(0,100,200);}"
                                       );

            this->durationTimer->stop();
            recording = false;
            rectRecording = false;//区域录制也要设置为false
            this->recordingRect = QRect(0,0,0,0);
        }
        else{
            //获取视频音频设备信息，决定使用哪个设备
            /*
            QList<QCameraInfo> _cameras = QCameraInfo::availableCameras();
            for (QCameraInfo _cameraInfo : _cameras){
                qDebug()<<_cameraInfo.description();
                qDebug() << _cameraInfo.deviceName();
            }
            return;
            */

            //音频输入（只使用第一个）
            QList<QAudioDeviceInfo> _audioDeviceInfo = QAudioDeviceInfo::availableDevices(QAudio::AudioInput);


            durationTimeLabel->setText("00:00:00");

            //设置当前输出视频文件名
            this->outputFilename = QDateTime::currentDateTime().toString("MM-dd  hh：mm：ss");//后面两个冒号是中文的

            //如果已经在运行，那么先停止
            if (process->isOpen())
                process->write("q");
            process->kill();

                        //ffmpeg -f gdigrab -i desktop -q:v 0.01 -vcodec mpeg4 -f mp4 out.mp4
            //ffmpeg -f dshow -i video="screen-capture-recorder" output.mkv

            QString _program = "ffmpeg.exe";
            //QString _inputFile = this->filename;
            //QString _outputFile = "d:/44.mp4";

            QStringList _arguments;

            //录制麦克风声音
            if (!_audioDeviceInfo.isEmpty()){
                _arguments.append("-f");
                _arguments.append( "dshow");
                _arguments.append("-i");
                _arguments.append( "audio=" + _audioDeviceInfo.at(0).deviceName());
            }

            //录屏方式gdigrab
            _arguments.append("-f");
            _arguments.append( "gdigrab");

            //设置录制范围
            if (this->recordingRect.width() > 0 && this->recordingRect.height() > 0)
            {
                //起始点
                _arguments.append("-offset_x");
                _arguments.append(QString::number(this->recordingRect.left()));
                _arguments.append("-offset_y");
                _arguments.append(QString::number(this->recordingRect.top()));

                //视频尺寸
                _arguments.append("-video_size");
                _arguments.append(QString::number(this->recordingRect.width()) + "*" + QString::number(this->recordingRect.height()));

                //是否显示录制区域
                _arguments.append("-show_region");
                _arguments.append( "1");
            }

            //视频输出质量帧率
            //_arguments.append("-r");
            //_arguments.append( "10");

            //桌面
            _arguments.append("-i");
            _arguments.append( "desktop");

            //视频输出质量
            _arguments.append("-q:v");
            _arguments.append( "0.01");

            //_arguments.append("-framerate");
            //_arguments.append("15");

            //视频编码格式
            _arguments.append("-vcodec");
            _arguments.append( "mpeg4");
            //_arguments.append( "libx264");

            //视频封装格式
            _arguments.append("-f");
            _arguments.append( "mp4");

            //替换原来的输出文件
            _arguments.append("-y");

            //输出视频文件
            _arguments.append(this->outputDirEdit->text().trimmed() + "/" + this->outputFilename + ".mp4");

            process->start(_program,_arguments);

            //正在录屏
            recording          = true;

            startButton->setText("结束");
            startButton->setText("结束录制");
            startButton->setStyleSheet("QPushButton{border:1px  groove rgb(250,50,10);"
                                       "border-radius:4px;background-color:rgb(250,50,10);"
                                       "color:white;}"
                                       "QPushButton:hover{background-color:rgb(180,10,0);}"
                                       );

            //开始计时
            durationTimer->start(30);

            /*
            _resAudio = openAudioCaptureDevice();   //打开音频源
            _resVideo = openScreenCaptureDevice();  //打开视频源
            _resOutput = openOutput();                    //打开输出文件


            if(_resVideo >= 0 && _resOutput >= 0 && _resAudio >= 0){
                recording          = true;
                muxing             = true;
                audioCapturing  = true;
                screenCapturing = true;

                startButton->setText("结束");

                startChildThreads();

                emit(startRecord());

                startButton->setText("结束录制");
                startButton->setStyleSheet("QPushButton{border:1px  groove rgb(250,50,10);"
                                           "border-radius:4px;background-color:rgb(250,50,10);"
                                           "color:white;}"
                                           "QPushButton:hover{background-color:rgb(180,10,0);}"
                                           );
            }
            */
        }
    }

    //更改输出路径
    if (_src == outputDirButton){
        QString _selected_dir = QFileDialog::getExistingDirectory(this,"选择文件夹",this->outputDirEdit->text(),QFileDialog::ShowDirsOnly);
        if (_selected_dir.isEmpty())
            this->outputDirEdit->setText(QStandardPaths::writableLocation(QStandardPaths::DesktopLocation));
        else
            this->outputDirEdit->setText(_selected_dir);
    }

    if (_src == openDirButton)
    {
        QString _dir = outputDirEdit->text().trimmed();
        QDesktopServices::openUrl(QUrl::fromLocalFile(_dir));
    }

    if (_src == videoAllScreenRadioButton ){
        //qDebug()<<videoAllScreenRadioButton->isChecked();
        this->recordingRect = QRect(0,0,0,0);
    }

    if (_src == videoRectScreenRadioButton){
        QWidget* _par = dynamic_cast<QWidget*>(this->parent());
        //先隐藏后最小化显示，才能保证正常画框
        _par->hide();
        _par->showMinimized();

        QTimer::singleShot(500,drawScreen,SLOT(show()));

        //设置是否为区域录制
        rectRecording = true;
    }
}

void ScreenRecord::onProcessFinished(int code,QProcess::ExitStatus status)
{
    qDebug()<<"process finished:"<<code<<status;

    //转换成功
    if (code == 0)
    {
        qDebug()<<"转换成功";
    }
    else
    {
        qDebug()<<"转换失败";
        QMessageBox::information(this,"转换失败","请检查参数",QMessageBox::Ok);
    }

    //QString ss;

    //for(QString str:processOutput)
    //    ss += str;
    //qDebug()<<process->readAllStandardOutput();
}

void ScreenRecord::onReadyReadStandardOutput()
{
    QString _output = process->readAllStandardOutput();

    if (_output.contains("time="))
    {
        QStringList _splitedStr = _output.split(' ',Qt::SkipEmptyParts);

        for(QString _str:_splitedStr)
        {
            if (_str.contains("time="))
            {
                QStringList _splitedStrNext = _str.split('=');
                if (_splitedStrNext.size() > 1)
                    durationTimeLabel->setText(_splitedStrNext.at(1));
            }
        }
    }
}

int ScreenRecord::openScreenCaptureDevice()
{
    /*视频源*/
    const AVInputFormat *_videoInputFormat = av_find_input_format("gdigrab");
    if (!_videoInputFormat){
        qDebug()<<"不能找到gdigrab";
        return -1;
    }

    //这里可以加参数打开，例如可以指定采集帧率
    AVDictionary *_options = NULL;
    av_dict_set(&_options, "framerate", "25", 0);         //帧率
    av_dict_set(&_options,"draw_mouse","0",0);          //是否抓取鼠标
    av_dict_set(&_options,"show_region","1",0);         //是否显示抓取的区域

    //是否选择了录制区域
    if (this->recordingRect.width() > 0 && this->recordingRect.height() > 0){
        QString _xs = QString::number(this->recordingRect.x());
        QString _ys = QString::number(this->recordingRect.y());
        QString _ws = QString::number((this->recordingRect.width() + 1) / 2 * 2);
        QString _hs = QString::number((this->recordingRect.height() + 1) / 2 * 2);
        QString _ss = _ws + "x" + _hs;

        av_dict_set(&_options,"offset_x",_xs.toStdString().c_str(),0);  //左上角起始点，默认为(0,0)
        av_dict_set(&_options,"offset_y",_ys.toStdString().c_str(),0);
        av_dict_set(&_options,"video_size",_ss.toStdString().c_str(),0);//获取的屏幕大小（像素），默认获取整个屏幕
    }

    if (avformat_open_input(&videoSourceFormatContext, "desktop", _videoInputFormat, &_options) != 0){
        qDebug()<<"无法打开视频输入流";
        return -1;
    }

    /*寻找流信息*/
    if (avformat_find_stream_info(videoSourceFormatContext, NULL) < 0){
        qDebug()<<"无法获取流信息";
        return -1;
    }

    /*判断是否是视频流*/
    if (videoSourceFormatContext->streams[0]->codecpar->codec_type != AVMEDIA_TYPE_VIDEO){
        qDebug()<<"无法获取视频流信息";
        return -1;
    }

    /*找到视频解码器*/
    const AVCodec *videoSourceCodec = avcodec_find_decoder(videoSourceFormatContext->streams[0]->codecpar->codec_id);
    if (videoSourceCodec == NULL){
        qDebug()<<"Codec not found.（没有找到视频解码器";
        return -1;
    }

    /*存储源视频帧尺寸*/
    sourceWidth  = videoSourceFormatContext->streams[0]->codecpar->width;
    sourceHeight = videoSourceFormatContext->streams[0]->codecpar->height;

    /*解码器上下文*/
    videoSourceCodecContext = avcodec_alloc_context3(videoSourceCodec);

    /*打开解码器*/
    if (avcodec_open2(videoSourceCodecContext, videoSourceCodec, NULL) < 0){
        qDebug()<<"Could not open codec.（无法打开解码器)";
        return -1;
    }

    /* put sample parameters */
    videoSourceCodecContext->bit_rate = 400000;

    /* resolution must be a multiple of two */
    //videoCodecContext->width  = outputWidth;
   // videoCodecContext->height = outputHeight;

    /* frames per second */
    AVRational _timeBase;
    _timeBase.num = 1;
    _timeBase.den = 25;
    videoSourceCodecContext->time_base = _timeBase;

    AVRational _frameRate;
    _frameRate.den = 1;
    _frameRate.num = 25;
    videoSourceCodecContext->framerate = _frameRate;

    /* emit one intra frame every ten frames
         * check frame pict_type before passing frame
         * to encoder, if frame->pict_type is AV_PICTURE_TYPE_I
         * then gop_size is ignored and the output of encoder
         * will always be I frame irrespective to gop_size
         */
    videoSourceCodecContext->gop_size = 25;
    videoSourceCodecContext->max_b_frames = 1;
    //videoCodecContext->pix_fmt = AV_PIX_FMT_YUV420P;

    //输出格式是AV_PIX_FMT_BGRA
    //qDebug()<<(videoSourceFormatContext->streams[0]->codecpar->format==AV_PIX_FMT_BGRA);

    videoSwsContext = sws_getContext(sourceWidth, sourceHeight, (AVPixelFormat)videoSourceFormatContext->streams[0]->codecpar->format,
                                     sourceWidth, sourceHeight, AV_PIX_FMT_YUV420P, SWS_BICUBIC, NULL, NULL, NULL);

    videoFrameSize = av_image_get_buffer_size(AV_PIX_FMT_YUV420P, sourceWidth, sourceHeight, 1);

    //申请30帧缓存
    videoFifoBuffer = av_audio_fifo_alloc(AV_SAMPLE_FMT_S16, 1, 30 * av_image_get_buffer_size(AV_PIX_FMT_YUV420P, sourceWidth, sourceHeight, 1));

    return 0;
}

int ScreenRecord::openAudioCaptureDevice()
{
    QList<QAudioDeviceInfo> _audioDeviceInfo = QAudioDeviceInfo::availableDevices(QAudio::AudioInput);
    if (_audioDeviceInfo.isEmpty()){
        qDebug()<<"没有可用的音频输入设备！";
        return -1;
    }

    QString _deviceName = "audio=" + _audioDeviceInfo.at(0).deviceName();

    //查找音频输入方式
    const AVInputFormat *_audioInputFormat = av_find_input_format("dshow");
    if (!_audioInputFormat){
        qDebug()<<"FFMPEG不能打开音频输入格式！";
        return -1;
    }

    if (avformat_open_input(&audioSourceFormatContext, _deviceName.toStdString().c_str(), _audioInputFormat, NULL) < 0){
        qDebug()<<"avformat_open_input:无法打开音频输入流)";
        return -1;
    }

    //寻找流信息
    if (avformat_find_stream_info(audioSourceFormatContext, NULL) < 0){
        qDebug()<<"avformat_find_stream_info:无法获取流信息";
        return -1;
    }

    if (audioSourceFormatContext->streams[0]->codecpar->codec_type != AVMEDIA_TYPE_AUDIO){
        qDebug()<<"Couldn't find video stream information.（无法获取音频流信息）";
        return -1;
    }

    //找到音频解码器
    const AVCodec *audioSourceCodec = avcodec_find_decoder(audioSourceFormatContext->streams[0]->codecpar->codec_id);
    if (audioSourceCodec == nullptr){
        qDebug()<<"audio Codec not found.（没有找到音频解码器）";
        return -1;
    }

    //创建音频解码上下文
    audioSourceCodecContext = avcodec_alloc_context3(audioSourceCodec);

    //将音频流的参数赋值给上下文
    if  (avcodec_parameters_to_context(audioSourceCodecContext, audioSourceFormatContext->streams[0]->codecpar) < 0){
        qDebug() << "Audio avcodec_parameters_to_context failed ";
        return -1;
    }

    //打开音频解码器
    if (avcodec_open2(audioSourceCodecContext, audioSourceCodec, NULL) < 0){
        qDebug()<<"can not find or open audio decoder!\n";
        return -1;
    }

    return 0;
}

int ScreenRecord::openOutput()
{
    int ret = -1;

    QString _outFilePath = this->outputDirEdit->text() + "/" + outputFilename  + "." + outputFileType;

    AVStream *videoStream = nullptr;
    AVStream *audioStream = nullptr;
    ret = avformat_alloc_output_context2(&outputFormatContext, nullptr, nullptr, _outFilePath.toStdString().c_str());
    if (ret < 0){
        qDebug() << "avformat_alloc_output_context2 failed";
        return -1;
    }

    //创建视频流
    if (videoSourceFormatContext->streams[0]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO)
    {
        //AVFormatContext第一个创建的流索引是0，第二个创建的流索引是1
        videoStream = avformat_new_stream(outputFormatContext, nullptr);
        if (!videoStream){
            qDebug() << "can not new stream for output";
            return -1;
        }

        videoOutputStreamIndex = videoStream->index;

        //时基，由用户指定
        AVRational _timebase;
        _timebase.num = 1;
        _timebase.den  = 25;
        videoStream->time_base = _timebase;


        //视频流编码器
        videoEncodeCodec = (AVCodec *)avcodec_find_encoder(outputFormatContext->oformat->video_codec);
        if (!videoEncodeCodec) {
            qDebug()<<"Could not find encoder for:"<<avcodec_get_name(AV_CODEC_ID_MPEG4);
            return -1;
        }

        //视频编码器的上下文
        videoEncodeCodecContext = avcodec_alloc_context3(videoEncodeCodec);
        if (!videoEncodeCodecContext) {
            qDebug()<<"Could not alloc an encoding context!";
            return -1;
        }

        videoEncodeCodecContext->time_base = _timebase;
        videoEncodeCodecContext->codec_id = outputFormatContext->oformat->video_codec;

        videoEncodeCodecContext->bit_rate = 400000;
        /*Resolution must be a multiple of two. */
        videoEncodeCodecContext->width = sourceWidth;
        //videoEncodeCodecContext->width = (sourceWidth + 15) /16 * 16;//宽度转化成16的倍数，否则会出现警告：[swscaler @ 2e171640] Warning: data is not aligned! This can lead to a speedloss
        videoEncodeCodecContext->height = sourceHeight;

        /* timebase: This is the fundamental unit of time (in seconds) in terms
         * of which frame timestamps are represented. For fixed-fps content,
         * timebase should be 1/framerate and timestamp increments should be
         * identical to 1. */

        videoEncodeCodecContext->gop_size = 25; /* emit one intra frame every twelve frames at most */
        videoEncodeCodecContext->pix_fmt = AV_PIX_FMT_YUV420P;

        videoEncodeCodecContext->codec_tag = 0;

        //正确设置sps/pps
        videoEncodeCodecContext->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;

        //打开视频编码器
        if ((avcodec_open2(videoEncodeCodecContext,videoEncodeCodec, NULL)) < 0){
            qDebug()<<"can not open the encoder\n";
            return -1;
        }

        //将视频编码上下文参数传给输出流
        ret = avcodec_parameters_from_context(videoStream->codecpar, videoEncodeCodecContext);
        if (ret < 0){
            qDebug() << "video:Output avcodec_parameters_from_context,error code:" << ret;
            return -1;
        }
    }

    //创建音频流
    if (audioSourceFormatContext->streams[0]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO)
    {
        //创建的第二个流，index默认是1
        audioStream = avformat_new_stream(outputFormatContext, nullptr);
        if (!audioStream){
            qDebug() << "can not new stream for output";
            return -1;
        }

        audioOutputStreamIndex = audioStream->index;

        //音频流编码器
        audioEncodeCodec = (AVCodec *)avcodec_find_encoder(outputFormatContext->oformat->audio_codec);
        if (!audioEncodeCodec) {
            qDebug()<<"Could not find audio encoder for:"<<avcodec_get_name(AV_CODEC_ID_MPEG4);
            return -1;
        }

        //音频编码器的上下文
        audioEncodeCodecContext = avcodec_alloc_context3(audioEncodeCodec);
        if (!audioEncodeCodecContext) {
            qDebug()<<"Could not alloc an audio encoding context!";
            return -1;
        }


        /**根据打开的视频文件设置编码参数**/
        audioEncodeCodecContext->sample_fmt       = audioEncodeCodec->sample_fmts ? audioEncodeCodec->sample_fmts[0] : AV_SAMPLE_FMT_FLTP;
        audioEncodeCodecContext->bit_rate            = 128000;
        audioEncodeCodecContext->sample_rate      = 44100;
        if (audioEncodeCodec->supported_samplerates) {
            audioEncodeCodecContext->sample_rate = audioEncodeCodec->supported_samplerates[0];
            for (int i = 0; audioEncodeCodec->supported_samplerates[i]; i++) {
                if (audioEncodeCodec->supported_samplerates[i] == 44100)
                    audioEncodeCodecContext->sample_rate = 44100;
            }
        }

        #if LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 28, 100)
        audioEncodeCodecContext->ch_layout.nb_channels = audioEncodeCodecContext->ch_layout.nb_channels;
        av_channel_layout_from_string(&audioEncodeCodecContext->ch_layout, "stereo");
        if (audioEncodeCodec->ch_layouts) {
            av_channel_layout_copy(&audioEncodeCodecContext->ch_layout, &audioEncodeCodec->ch_layouts[0]);
            for (int i = 0; audioEncodeCodec->ch_layouts[i].nb_channels; i++) {
                AVChannelLayout stereo_layout = AV_CHANNEL_LAYOUT_STEREO;
                if (av_channel_layout_compare(&audioEncodeCodec->ch_layouts[i], &stereo_layout) == 0)
                    av_channel_layout_from_string(&audioEncodeCodecContext->ch_layout, "stereo");
            }
        }
        audioEncodeCodecContext->ch_layout.nb_channels = audioEncodeCodecContext->ch_layout.nb_channels;
#else
        audioEncodeCodecContext->channels = av_get_channel_layout_nb_channels(audioEncodeCodecContext->channel_layout);
        audioEncodeCodecContext->channel_layout = AV_CH_LAYOUT_STEREO;
        if (audioEncodeCodec->channel_layouts) {
            audioEncodeCodecContext->channel_layout = audioEncodeCodec->channel_layouts[0];
            for (int i = 0; audioEncodeCodec->channel_layouts[i]; i++) {
                if (audioEncodeCodec->channel_layouts[i] == AV_CH_LAYOUT_STEREO)
                    audioEncodeCodecContext->channel_layout = AV_CH_LAYOUT_STEREO;
            }
        }
        audioEncodeCodecContext->channels = av_get_channel_layout_nb_channels(audioEncodeCodecContext->channel_layout);
#endif

        //时基
        AVRational _timeBase;
        _timeBase.den = audioEncodeCodecContext->sample_rate;
        _timeBase.num = 1;

        audioStream->time_base                    = _timeBase;
        audioEncodeCodecContext->time_base = _timeBase;

        audioEncodeCodecContext->codec_tag = 0;
        audioEncodeCodecContext->flags        |= AV_CODEC_FLAG_GLOBAL_HEADER;

        if (!check_sample_fmt(audioEncodeCodec, audioEncodeCodecContext->sample_fmt)) {
            qDebug() << "Encoder does not support sample format " << av_get_sample_fmt_name(audioEncodeCodecContext->sample_fmt);
            return -1;
        }

        //打开音频编码器，打开后frame_size被设置
        if (avcodec_open2(audioEncodeCodecContext, audioEncodeCodec, 0) < 0){
            qDebug()<<"不能打开音频编码上下文！";
            return -1;
        }

        audioEncodeFrameSize = audioEncodeCodecContext->frame_size;
        if (audioEncodeFrameSize <= 0)
            audioEncodeFrameSize = 1024;

        //将音频编码上下文参数传给输出流
        ret = avcodec_parameters_from_context(audioStream->codecpar, audioEncodeCodecContext);
        if (ret < 0){
            qDebug() << "audio:Output avcodec_parameters_from_context,error code:" << ret;
            return -1;
        }

        //设置音频转化参数
        audioSwrContext = swr_alloc();
        if (!audioSwrContext){
            qDebug()<<"swr_alloc failed!";
            return -1;
        }

        #if LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 28, 100)
        av_opt_set_int(audioSwrContext, "in_channel_count", audioSourceCodecContext->ch_layout.nb_channels, 0); //2
#else
        av_opt_set_int(audioSwrContext, "in_channel_count", audioSourceCodecContext->channels, 0); //2
#endif
        av_opt_set_int(audioSwrContext, "in_sample_rate", audioSourceCodecContext->sample_rate, 0);//41000
        av_opt_set_sample_fmt(audioSwrContext, "in_sample_fmt", audioSourceCodecContext->sample_fmt, 0);//AV_SAMPLE_FMT_S16   (1)

#if LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 28, 100)
        av_opt_set_int(audioSwrContext, "out_channel_count", audioEncodeCodecContext->ch_layout.nb_channels, 0);//2
#else
        av_opt_set_int(audioSwrContext, "out_channel_count", audioEncodeCodecContext->channels, 0);//2
#endif

        if (swr_init(audioSwrContext) < 0){
            qDebug()<<"swr_init failed!";
            return -1;
        }
    }

    //打开输出文件
    if (!(outputFormatContext->oformat->flags & AVFMT_NOFILE)){
        if (avio_open(&outputFormatContext->pb,_outFilePath.toStdString().c_str(), AVIO_FLAG_WRITE) < 0){
            qDebug()<<"can not open output file handle!\n";
            return -1;
        }
    }

    //写文件头
    if (avformat_write_header(outputFormatContext, 0) < 0){
        qDebug() << "avformat_write_header failed";
        return -1;
    }

    return 0;
}

void ScreenRecord::releaseGlobals()
{
    qDebug()<<"start release globales!";
    /** *******全局资源******** **/
    /*视频帧获取端*/
    if (videoSwsContext != nullptr){
        sws_freeContext(videoSwsContext);
        videoSwsContext = nullptr;
    }

    if (videoSourceCodecContext != nullptr)
        avcodec_free_context(&videoSourceCodecContext);

    if (videoSourceFormatContext != nullptr)
        avformat_close_input(&videoSourceFormatContext);

    /*音频获取端*/
    if (audioSwrContext != nullptr)
        swr_free(&audioSwrContext);

    qDebug()<<"start release audioSourceCodecContext!";
    if (audioSourceCodecContext != nullptr){
        //avcodec_close(audioSourceCodecContext);
        avcodec_free_context(&audioSourceCodecContext);
    }
    qDebug()<<"end release audioSourceCodecContext!";


    qDebug()<<"start release audioSourceFormatContext!";
    if (audioSourceFormatContext != nullptr)
        avformat_close_input(&audioSourceFormatContext);
    qDebug()<<"end release audioSourceFormatContext!";

    /*输出端*/
    qDebug()<<"start release videoEncodeCodecContext!";
    if (videoEncodeCodecContext != nullptr)
        avcodec_free_context(&videoEncodeCodecContext);
    qDebug()<<"end release videoEncodeCodecContext!";

    qDebug()<<"start release audioEncodeCodecContext!";
    if(audioEncodeCodecContext != nullptr)
        avcodec_free_context(&audioEncodeCodecContext);
    qDebug()<<"end release audioEncodeCodecContext!";

    qDebug()<<"start release outputFormatContext!";
    if (outputFormatContext != nullptr){

        if (!(outputFormatContext->oformat->flags & AVFMT_NOFILE))
            avio_close(outputFormatContext->pb);
        avformat_free_context(outputFormatContext );
        outputFormatContext  = nullptr;        
    }
    qDebug()<<"end release outputFormatContext!";

    if (videoFifoBuffer != nullptr)
        av_audio_fifo_free(videoFifoBuffer);

    qDebug()<<"start release audioFifoBuffer!"<<recording<<screenCapturing<<audioCapturing;
    if (audioFifoBuffer != nullptr){
        qDebug()<<av_audio_fifo_size(audioFifoBuffer);

        av_audio_fifo_free(audioFifoBuffer);
        audioFifoBuffer = nullptr;
    }
    qDebug()<<"end release audioFifoBuffer!";


    /** *******全局资源******* **/
    qDebug()<<"end release globales!";
}

void ScreenRecord::stopChildThreads()
{
    /*结束录屏线程*/
    if (screenCaptureThread.isRunning()){
        screenCaptureThread.quit();
        screenCaptureThread.wait();
    }

    /*结束音频线程*/
    if (audioCaptureThread.isRunning()){
        audioCaptureThread.quit();
        audioCaptureThread.wait();
    }

    /*结束合并音视频线程*/
    if (muxerThread.isRunning()){
        muxerThread.quit();
        muxerThread.wait();
    }
}

void ScreenRecord::startChildThreads()
{
    /*开始录屏线程*/
    if (!screenCaptureThread.isRunning())
        screenCaptureThread.start();

    /*开始录音线程*/
    if (!audioCaptureThread.isRunning())
        audioCaptureThread.start();

    /*开始合并音视频线程*/
    if (!muxerThread.isRunning())
        muxerThread.start();
}

QString ScreenRecord::getSpeakerDeviceName()
{
    return NULL;
}

