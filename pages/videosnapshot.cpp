#include "videosnapshot.h"

VideoSnapshot::VideoSnapshot(QWidget *parent)
    : QWidget{parent}
{
    QFont ft;
    ft.setPointSize(12);

    openVideoButton = new QPushButton("打开视频",this);
    connect(openVideoButton,&QPushButton::pressed,this,&VideoSnapshot::onButtonPressed);

    convertButton = new QPushButton("片段截图",this);
    connect(convertButton,&QPushButton::pressed,this,&VideoSnapshot::onButtonPressed);
    convertButton->setFont(ft);
    convertButton->setStyleSheet("QPushButton{border:1px  groove rgb(10,150,250);"
                               "border-radius:4px;background-color:rgb(10,150,255);"
                               "color:white;}"
                               "QPushButton:hover{background-color:rgb(0,100,200);}"
                               );

    singleButton = new QPushButton("单张截图",this);
    connect(singleButton,&QPushButton::pressed,this,&VideoSnapshot::onButtonPressed);
    singleButton->setFont(ft);
    singleButton->setStyleSheet("QPushButton{border:1px  groove rgb(10,150,250);"
                               "border-radius:4px;background-color:rgb(10,150,255);"
                               "color:white;}"
                               "QPushButton:hover{background-color:rgb(0,100,200);}"
                               );

    player = new QPlayer(this);
    connect(player->mediaPlayer,&QMediaPlayer::metaDataAvailableChanged,this,&VideoSnapshot::getMediaInfo);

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
    //outputDirEdit->setText(desktopDir);
    outputDirEdit->setText(FILE_DIRECTORY);

    outputDirButton = new QPushButton("更改目录",this);
    outputDirButton->setEnabled(false);
    ft.setPointSize(12);
    outputDirButton->setFont(ft);
    outputDirButton->setStyleSheet("QPushButton{border:1px  groove gray;border-radius:4px;}"
                                                 "QPushButton:hover{border:0px;background-color:rgb(10,150,250);color:white;}"
                                                 );
    connect(outputDirButton,SIGNAL(pressed()),this,SLOT(onButtonPressed()));

    //process
    process = new QProcess(this);
    process->setProcessChannelMode(QProcess::MergedChannels);
    connect(process,SIGNAL(finished(int,QProcess::ExitStatus)),this,SLOT(onProcessFinished(int,QProcess::ExitStatus)));
    //connect(process,&QProcess::readyReadStandardOutput,this,&RemoveVideoWaterMark::onReadyReadStandardOutput);

    progressLabel = new QLabel("",this);

    tipLabel = new QLabel(this);
    tipLabel->setText("说明:点击 [ 设置开始时间，点击 ] 设置结束时间！");

    fps = -1;
}

void VideoSnapshot::onButtonPressed()
{
    QPushButton *_sender = dynamic_cast<QPushButton*>(sender());

    //打开视频
    if (_sender == openVideoButton){
        //选择视频文件
          QString _filename = QFileDialog::getOpenFileName(this,tr("选择视频文件"),".",tr("视频格式(*.avi *.mp4 *.flv *.mkv *.*)"));
          QFile file(_filename);
          if(!file.open(QIODevice::ReadOnly))
              return;

          this->filename = _filename;

          //initilaize player
          player->initialize();
          player->start(_filename);
          player->mediaPlayer->pause();
          /*
          {
              QMessageBox::information(NULL, "Title", "Content", QMessageBox::Ok, QMessageBox::Ok);
              return;
          }
        */
    }

    if (_sender == singleButton)
    {
        if (player != nullptr && player->mediaPlayer->duration() > 0)
        {
            qint64 _curPos =  player->mediaPlayer->position();
            QString _timeStr = convertMillisecondToString(_curPos);

            //如果已经在运行，那么先停止
            if (process->isOpen())
                process->write("q");

            process->kill();

            processOutput.clear();
            //progressLabel->setText("0%");

            //ffmpeg -i input.flv -ss 00:00:7.435 -vframes 1 out.png
            //ffmpeg -ss 00:50:00  -i RevolutionOS.rmvb sample.jpg  -r 1 -vframes 1 -an -f mjpeg
            QString _program = "ffmpeg.exe";
            QString _inputFile = this->filename;
            QString _outputFile = FILE_DIRECTORY + "/";

            QStringList _arguments;

            //输入视频文件
            _arguments.append("-i");
            _arguments.append( _inputFile);

            //时间
            _arguments.append("-ss");
            _arguments.append(_timeStr);

            //vframes滤镜
            _arguments.append("-vframes");
            _arguments.append("1");

            //替换原来的文件
            _arguments.append("-y");

            //输出文件，根据当前时间确定文件名
            QString _name = QDateTime::currentDateTime().toString("MM-dd  hh：mm：ss");//后面两个冒号是中文的
            _outputFile += _name;
            _outputFile += ".jpg";//存储为jpeg图片文件

            _arguments.append(_outputFile);

            process->start(_program,_arguments);
        }
    }

    if (_sender == convertButton)
    {
        if (player != nullptr && player->mediaPlayer->duration() > 0)
        {
            QString _startTime = convertMillisecondToString(player->startTime);
            QString _endTime = convertMillisecondToString(player->endTime);

            //如果已经在运行，那么先停止
            if (process->isOpen())
                process->write("q");

            process->kill();

            processOutput.clear();
            progressLabel->setText("0%");

            //ffmpeg -i input.flv -vf "select='eq(pict_type,PICT_TYPE_I)'" -vsync vfr thumb%04d.png
            QString _program = "ffmpeg.exe";
            QString _inputFile = this->filename;
            QString _outputFile = FILE_DIRECTORY + "/";

            QStringList _arguments;

            //输入视频文件
            _arguments.append("-i");
            _arguments.append( _inputFile);

            //开始时间/结束时间
            _arguments.append("-ss");
            _arguments.append(_startTime);
            _arguments.append("-to");
            _arguments.append(_endTime);

            //vframes滤镜
            _arguments.append("-vf");
            _arguments.append("fps=" + QString::number(fps));

            //替换原来的文件
            _arguments.append("-y");

            //输出文件
            QFileInfo _fileInfo(this->filename);
            _outputFile += _fileInfo.baseName();
            _outputFile += "-%03d.jpg";

            _arguments.append(_outputFile);

            process->start(_program,_arguments);
        }
    }
    /*
    //更改目录
    if (_sender == outputDirButton){
        QString _selectedDir = QFileDialog::getExistingDirectory(this,"选择输出文件夹","./");
        if (!_selectedDir.isEmpty())
            outputDirEdit->setText(_selectedDir);
    */
}

void VideoSnapshot::getMediaInfo(bool av)
{
    if (av)
    {
        //视频帧率
        fps = player->mediaPlayer->metaData( QMediaMetaData::VideoFrameRate).toDouble();
    }
    else
    {
        qDebug()<<"媒体meta数据不能获取";
        fps = -1;
    }
}

void VideoSnapshot::onProcessFinished(int code,QProcess::ExitStatus status)
{
    qDebug()<<"process finished:"<<code<<status;

    //转换成功
    if (code == 0)
    {
        qDebug()<<"转换成功";
        progressLabel->setText("100%");
        //QMessageBox::information(this,"转换成功","转换成功",QMessageBox::Ok);
    }
    else
    {
        qDebug()<<"转换失败";
        QMessageBox::information(this,"转换失败","请检查参数",QMessageBox::Ok);
    }

    QString ss;

    for(QString str:processOutput)
        ss += str;
    //qDebug()<<process->readAllStandardOutput();
}

void VideoSnapshot::onReadyReadStandardOutput()
{
    QString _output = process->readAllStandardOutput();

    processOutput += _output.split("\r\n",Qt::KeepEmptyParts);
    //processOutput += _output;

    //qDebug()<<_output;

    qDebug()<<_output.split("\r\n",Qt::KeepEmptyParts)<<"\n";

    //设置的时间
    qint64 _duration = this->player->endTime - this->player->startTime;

    if (_output.contains("time="))
    {
        QStringList _splitedStr = _output.split(' ',Qt::SkipEmptyParts);
        for(QString _str:_splitedStr)
        {
            if (_str.contains("time="))
            {
                QStringList _splitedStrNext = _str.split('=');
                if (_splitedStrNext.size() > 1){
                    QTime _time = QTime::fromString(_splitedStrNext.at(1));
                    qlonglong _ms = 1000*(_time.hour() * 60 * 60 + _time.minute() * 60 + _time.second()) + _time.msec();

                    int _prog = 0;
                    if (_duration > 0)
                        _prog = 100.0 * _ms / _duration;
                    progressLabel->setText(QString("%1%").arg(_prog));
                }
            }
        }
    }
}

void VideoSnapshot::paintEvent(QPaintEvent*)
{
    int _internal = 10;
    int _openHeight = 30;
    int _convertHeight = 40;

    openVideoButton->setGeometry(20,10,100,_openHeight);

    player->setGeometry(10,openVideoButton->geometry().bottom() + 10,
                                       this->width() - 20,
                                       this->height() - _openHeight - _convertHeight - 6*_internal - 60);

    //视频输出label
    outputDirLabel->setGeometry(10,this->height() - 50,80,30);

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

    //片段按钮
    convertButton->setGeometry(outputDirButton->geometry().left(),
                                                  player->geometry().bottom() + 20,
                                                  100,_convertHeight);

    //单张截图按钮
    singleButton->setGeometry(convertButton->geometry().left() - 100 - 20,
                                                convertButton->geometry().top(),
                                                100,_convertHeight);

    //进度显示
    progressLabel->setGeometry(convertButton->geometry().right() + 20,
                                            convertButton->geometry().top(),
                                            100,_convertHeight);

    //提示按钮
    tipLabel->setGeometry(20,singleButton->geometry().top(),
                          singleButton->geometry().left() - 20,_convertHeight);
}
