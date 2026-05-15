#include "video2gif.h"

Video2Gif::Video2Gif(QWidget *parent)
    : QWidget{parent}
{
    process = new QProcess(this);
    process->setProcessChannelMode(QProcess::MergedChannels);
    connect(process,SIGNAL(finished(int,QProcess::ExitStatus)),this,SLOT(replyProcessFinished(int,QProcess::ExitStatus)));
    connect(process,&QProcess::readyReadStandardOutput,this,&Video2Gif::replyReadyReadStandardOutput);

    //桌面路径
    QString desktopDir = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);

    //字体
    QFont ft;
    ft.setPointSize(14);

    openVideoButton = new QPushButton("打开视频",this);
    connect(openVideoButton,&QPushButton::pressed,this,&Video2Gif::replyButtonPressed);
    /*
    openVideoButton->setStyleSheet("QPushButton{border:1px  groove rgb(10,150,250);"
                               "border-radius:4px;background-color:rgb(10,150,255);"
                               "color:white;}"
                               "QPushButton:hover{background-color:rgb(0,100,200);}"
                               );
    */

    fpsLabel = new QLabel("帧 率",this);
    fpsEdit    = new QLineEdit(this);
    fpsEdit->setValidator(new QIntValidator(fpsEdit));

    sizeLabel  = new QLabel("宽 度",this);
    sizeEdit    = new QLineEdit(this);

    convertButton = new QPushButton("转 换",this);
    connect(convertButton,&QPushButton::pressed,this,&Video2Gif::replyButtonPressed);
    ft.setPointSize(12);
    convertButton->setFont(ft);
    convertButton->setStyleSheet("QPushButton{border:1px  groove rgb(10,150,250);"
                               "border-radius:4px;background-color:rgb(10,150,255);"
                               "color:white;}"
                               "QPushButton:hover{background-color:rgb(0,100,200);}"
                               );

    progressLabel = new QLabel("",this);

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
    ft.setPointSize(12);
    outputDirButton->setFont(ft);
    outputDirButton->setStyleSheet("QPushButton{border:1px  groove gray;border-radius:4px;}"
                                                 "QPushButton:hover{border:0px;background-color:rgb(10,150,250);color:white;}"
                                                 );
    connect(outputDirButton,SIGNAL(pressed()),this,SLOT(replyButtonPressed()));

    //打开路径按钮
    openDirButton = new QPushButton("打开路径",this);
    openDirButton->setFont(ft);
    openDirButton->setStyleSheet("QPushButton{border:1px  groove gray;border-radius:4px;}"
                                 "QPushButton:hover{border:0px;background-color:rgb(10,150,250);color:white;}"
                                 );
    connect(openDirButton,SIGNAL(pressed()),this,SLOT(replyButtonPressed()));

    player = new QPlayer(this);

    //媒体meta数据可获取时获取
    connect(player->mediaPlayer,&QMediaPlayer::metaDataAvailableChanged,this,&Video2Gif::getMediaInfo);
}

void Video2Gif::getMediaInfo(bool av)
{
    if (av)
    {
        double _fps = player->mediaPlayer->metaData( QMediaMetaData::VideoFrameRate).toDouble();
        fpsEdit->setText(QString::number(_fps));

        QSize _size = player->mediaPlayer->metaData( QMediaMetaData::Resolution).toSize();
        sizeEdit->setText(QString::number(_size.width()));
        //qDebug()<<"视频长度:"<<player->mediaPlayer->metaData(QMediaMetaData::Duration);
    }
    else
    {
        qDebug()<<"媒体meta数据不能获取";
    }
}

void Video2Gif::replyButtonPressed()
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

          /*
          {
              QMessageBox::information(NULL, "Title", "Content", QMessageBox::Ok, QMessageBox::Ok);
              return;
          }
        */          
    }

    //转换
    if (_sender == convertButton){
        //如果已经在运行，那么先停止
        if (process->isOpen())
            process->write("q");

        process->kill();

        //设置开始时间和结束时间
        QTime _startTime(0,0,0);
        _startTime = _startTime.addMSecs(player->startTime);        ;
        QString _startTimeStr = _startTime.toString("HH:mm:ss.zzz");

        QTime _endTime(0,0,0);
        _endTime = _endTime.addMSecs(player->endTime);
        QString _endTimeStr = _endTime.toString("HH:mm:ss.zzz");

        //qDebug()<<_startTimeStr<<_endTimeStr;

        /*
        ffmpeg_path+="ffmpeg422/";
        QString strCmd=QString("ffmpeg422/ffprobe.exe -v quiet -of json -i \"%1\"  -show_streams").arg(in_file);

        QProcess process;
       // process.setWorkingDirectory(ffmpeg_path);
        // process.setReadChannel(QProcess::StandardOutput);
        process.start(strCmd);
        process.waitForFinished();
        return process.readAll();
        */

        processOutput.clear();
        progressLabel->setText("0%");

        QString _program = "ffmpeg.exe";
        QString _inputFile = this->filename;
        QString _outputFile = "d:/44.gif";

        QStringList _arguments;

        //开始时间(放在-i之前，加快速度)
        _arguments.append("-ss");
        _arguments.append(_startTimeStr);

        //输入视频文件
        _arguments.append("-i");
        _arguments.append( _inputFile);

        //结束时间
        _arguments.append("-to");
        _arguments.append(_endTimeStr);

        //帧率
        QString _fps = fpsEdit->text().trimmed();
        if (!_fps.isEmpty() && _fps.toInt() > 0){
            _arguments.append("-r");
            _arguments.append(_fps);
        }

        //分辨率（固定宽高比，这里只指定宽度）
        QString _resStr = sizeEdit->text().trimmed();
        if (!_resStr.isEmpty() && _resStr.toInt() > 10){
            _arguments.append("-vf");
            _arguments.append("scale=" + _resStr + ":-1");
            //_arguments.append("-s");
            //_arguments.append("480*320");
        }

        //输出文件
        QString _outDir = outputDirEdit->text().trimmed();
        if (_outDir.isEmpty()){
            _arguments.append(_outputFile);
        }
        else{
            _outputFile = _outDir + "/";

            QFileInfo _fileInfo(this->filename);
            _outputFile += _fileInfo.baseName();
            _outputFile += ".gif";

            //当前输出的文件是否已经存在
            QFile _file(_outputFile);
            if (_file.exists())
                _file.remove();

            _arguments.append(_outputFile);
        }

        process->start(_program,_arguments);
    }

    //更改目录
    if (_sender == outputDirButton){
        QString _selectedDir = QFileDialog::getExistingDirectory(this,"选择输出文件夹","./");
        if (!_selectedDir.isEmpty())
            outputDirEdit->setText(_selectedDir);

        /*
        if (process->isOpen())
            process->write("q");
       */
    }

    if (_sender == openDirButton)
    {
        QString _dir = outputDirEdit->text().trimmed();
        QDesktopServices::openUrl(QUrl::fromLocalFile(_dir));
    }
}

void Video2Gif::replyProcessFinished(int code,QProcess::ExitStatus status)
{
    qDebug()<<"process finished:"<<code<<status;

    //转换成功
    if (code == 0)
    {
        qDebug()<<"转换成功";
        progressLabel->setText("100%");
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

void Video2Gif::replyReadyReadStandardOutput()
{
    QString _output = process->readAllStandardOutput();

    processOutput += _output.split("\r\n",Qt::KeepEmptyParts);
    //processOutput += _output;

    //qDebug()<<_output;

    //qDebug()<<_output.split("\r\n",Qt::KeepEmptyParts)<<"\n";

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

void Video2Gif::paintEvent(QPaintEvent*)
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

    //打开输出路径按钮
    openDirButton->setGeometry(outputDirButton->geometry().right() + 5,
                               outputDirButton->geometry().top(),
                               outputDirButton->width(),
                               outputDirButton->height());

    //转换按钮
    convertButton->setGeometry(outputDirButton->geometry().left(),
                                                  outputDirButton->geometry().top() - 20 - _convertHeight,
                                                  100,_convertHeight);

    //进度显示
    progressLabel->setGeometry(convertButton->geometry().right() + 20,
                                            convertButton->geometry().top(),
                                            100,_convertHeight);

    //帧率
    fpsLabel->setGeometry(10,convertButton->geometry().top(),50,_convertHeight);
    fpsEdit->setGeometry(fpsLabel->geometry().right() + 5,fpsLabel->geometry().top()+10,50,_convertHeight - 20);

    //视频宽度
   sizeLabel->setGeometry(fpsEdit->geometry().right() + 40,fpsLabel->geometry().top(),50,_convertHeight);
   sizeEdit->setGeometry(sizeLabel->geometry().right() + 5,sizeLabel->geometry().top()+10,50,_convertHeight - 20);
}

