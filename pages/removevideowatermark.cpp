#include "removevideowatermark.h"

RemoveVideoWaterMark::RemoveVideoWaterMark(QWidget *parent)
    : QWidget{parent}
{
    QFont ft;
    ft.setPointSize(12);

    openVideoButton = new QPushButton("打开视频",this);
    connect(openVideoButton,&QPushButton::pressed,this,&RemoveVideoWaterMark::onButtonPressed);

    convertButton = new QPushButton("处 理",this);
    connect(convertButton,&QPushButton::pressed,this,&RemoveVideoWaterMark::onButtonPressed);
    convertButton->setFont(ft);
    convertButton->setStyleSheet("QPushButton{border:1px  groove rgb(10,150,250);"
                               "border-radius:4px;background-color:rgb(10,150,255);"
                               "color:white;}"
                               "QPushButton:hover{background-color:rgb(0,100,200);}"
                               );

    player = new QPlayer(this);
    connect(player->mediaPlayer,&QMediaPlayer::metaDataAvailableChanged,this,&RemoveVideoWaterMark::getMediaInfo);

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
    connect(process,&QProcess::readyReadStandardOutput,this,&RemoveVideoWaterMark::onReadyReadStandardOutput);

    tipLabel = new QLabel(this);
    tipLabel->setText("说明：可移动红框或者拖动右边框、下边框更改位置和大小！");

    progressLabel = new QLabel("",this);
}

void RemoveVideoWaterMark::onButtonPressed()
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
          player->rangeRect->setVisible(true);

          /*
          {
              QMessageBox::information(NULL, "Title", "Content", QMessageBox::Ok, QMessageBox::Ok);
              return;
          }
        */
    }

    //转换
    if (_sender == convertButton)
    {
        getMarkRange(markX,markY,markWidth,markHeight);

        //如果已经在运行，那么先停止
        if (process->isOpen())
            process->write("q");

        process->kill();

        processOutput.clear();
        progressLabel->setText("0%");

        //参数例子
        //ffmpeg -i 1.mp4 -vf delogo=x=300:y=10:w=80:h=30:show=0 out1.mp4

        QString _program = "ffmpeg.exe";
        QString _inputFile = this->filename;
        QString _outputFile = QString();

        QStringList _arguments;

        //输入视频文件
        _arguments.append("-i");
        _arguments.append( _inputFile);

        //delogo的参数
        QString _delogoStr = "delogo=x=%1:y=%2:w=%3:h=%4:show=0";
        _delogoStr  = _delogoStr.arg(markX).arg(markY).arg(markWidth).arg(markHeight);

        _arguments.append("-vf");
        _arguments.append( _delogoStr);

        //替换原来的文件
        _arguments.append("-y");

        //输出文件
        QString _outDir = outputDirEdit->text().trimmed();
        if (_outDir.isEmpty()){
            _arguments.append(_outDir + "/out.mp4");
        }
        else{
            //设置输出文件名
            _outputFile = _outDir + "/";

            QFileInfo _fileInfo(this->filename);
            _outputFile += _fileInfo.baseName();
            _outputFile += "-out";
            _outputFile += ".";
            _outputFile += _fileInfo.suffix();

            //当前输出的文件是否已经存在
            QFile _file(_outputFile);
            if (_file.exists())
                _file.remove();

            _arguments.append(_outputFile);
        }

        process->start(_program,_arguments);
    }

    /*
    //更改目录
    if (_sender == outputDirButton){
        QString _selectedDir = QFileDialog::getExistingDirectory(this,"选择输出文件夹","./");
        if (!_selectedDir.isEmpty())
            outputDirEdit->setText(_selectedDir);
    */
}

void RemoveVideoWaterMark::getMediaInfo(bool av)
{
    if (av)
    {
        //视频帧率
        //double _fps = player->mediaPlayer->metaData( QMediaMetaData::VideoFrameRate).toDouble();

        //视频大小
        QSize _size = player->mediaPlayer->metaData( QMediaMetaData::Resolution).toSize();
        videoWidth = _size.width();
        videoHeight = _size.height();

        double _rate = player->mediaPlayer->metaData( QMediaMetaData::VideoFrameRate).toDouble();

        qDebug()<<_rate;
    }
    else
    {
        qDebug()<<"媒体meta数据不能获取";
        videoWidth = -1;
        videoHeight = -1;
    }
}

void RemoveVideoWaterMark::getMarkRange(int &x,int &y,int &width,int &height)
{
    width = -1;
    height = -1;

    QRectF _videoRect = player->videoItem->boundingRect();
    QPointF _rangePos = player->rangeRect->pos();
    QRectF _rangeRect = player->rangeRect->rect();

    float _rLeft = _rangePos.x();
    float _rTop = _rangePos.y();
    float _rRight = _rLeft + _rangeRect.width();
    float _rBottom = _rTop + _rangeRect.height();

    //获取剪切区域在视频画面中的实际范围
    if (videoWidth < 0 || videoHeight < 0)
        return;

    float _left = _rLeft;
    if (_left < _videoRect.left())
        _left = _videoRect.left();

    float _right = _rRight;
    if (_right > _videoRect.right())
        _right = _videoRect.right();

    float _top = _rTop;
    if (_top < _videoRect.top())
        _top = _videoRect.top();

    float _bottom = _rBottom;
    if (_bottom > _videoRect.bottom())
        _bottom = _videoRect.bottom();

    //视频大小是按比例缩小放大
    float _ratio = videoWidth / _videoRect.width();

    //在视频画面以外
    if (_left >= _right || _top >= _bottom)
    {
        x = 1;
        y = 1;
        width = videoWidth - 1;
        height = videoHeight - 1;
        return;
    }

    x = qRound((_left - _videoRect.left()) * _ratio);
    y = qRound((_top - _videoRect.top()) * _ratio);
    width  = qRound((_right - _left) * _ratio);
    height = qRound((_bottom - _top) * _ratio);

    //x，y不能等于0
    if (x == 0)
    {
        x = 1;
        markWidth -= 1;
    }

    if (y == 0)
    {
        y = 1;
        markHeight -= 1;
    }

    //不能等于视频的宽度和高度
    if (x + width == videoWidth)
        width = width - 1;

    if (y + height == videoHeight)
        height = height - 1;
}

void RemoveVideoWaterMark::onProcessFinished(int code,QProcess::ExitStatus status)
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

void RemoveVideoWaterMark::onReadyReadStandardOutput()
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

void RemoveVideoWaterMark::paintEvent(QPaintEvent*)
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

    //转换按钮
    convertButton->setGeometry(outputDirButton->geometry().left(),
                                                  player->geometry().bottom() + 20,
                                                  100,_convertHeight);

    //进度显示
    progressLabel->setGeometry(convertButton->geometry().right() + 20,
                                            convertButton->geometry().top(),
                                            100,_convertHeight);

    //提示按钮
    tipLabel->setGeometry(20,convertButton->geometry().top(),
                          convertButton->geometry().left() - 20,_convertHeight);
}
