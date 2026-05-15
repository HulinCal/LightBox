#include "videocut.h"

VideoCut::VideoCut(QWidget *parent)
    : QWidget{parent}
{
    videoWidth = -1;
    videoHeight = -1;

    process = new QProcess(this);
    process->setProcessChannelMode(QProcess::MergedChannels);
    connect(process,SIGNAL(finished(int,QProcess::ExitStatus)),this,SLOT(replyProcessFinished(int,QProcess::ExitStatus)));
    connect(process,&QProcess::readyReadStandardOutput,this,&VideoCut::replyReadyReadStandardOutput);

    //桌面路径
    QString desktopDir = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);

    //字体
    QFont ft;
    ft.setPointSize(14);

    openVideoButton = new QPushButton("打开视频",this);
    connect(openVideoButton,&QPushButton::pressed,this,&VideoCut::replyButtonPressed);
    /*
    openVideoButton->setStyleSheet("QPushButton{border:1px  groove rgb(10,150,250);"
                               "border-radius:4px;background-color:rgb(10,150,255);"
                               "color:white;}"
                               "QPushButton:hover{background-color:rgb(0,100,200);}"
                               );
    */

    checkbox = new QCheckBox("画面剪切", this);
    checkbox->setChecked(false);
    connect(checkbox,SIGNAL(stateChanged(int)),SLOT(onStateChanged(int)));

    widthLabel = new QLabel("宽 度",this);
    widthEdit    = new QLineEdit(this);
    widthEdit->setEnabled(false);
    widthEdit->setValidator(new QIntValidator(widthEdit));

    heightLabel  = new QLabel("高 度",this);
    heightEdit    = new QLineEdit(this);
    heightEdit->setEnabled(false);
    heightEdit->setValidator(new QIntValidator(heightEdit));

    //起始x
    xLabel  = new QLabel("起始x",this);
    xEdit    = new QLineEdit(this);
    xEdit->setEnabled(false);
    xEdit->setValidator(new QIntValidator(xEdit));

    //起始y
    yLabel  = new QLabel("起始y",this);
    yEdit    = new QLineEdit(this);
    yEdit->setEnabled(false);
    yEdit->setValidator(new QIntValidator(yEdit));

    convertButton = new QPushButton("转 换",this);
    connect(convertButton,&QPushButton::pressed,this,&VideoCut::replyButtonPressed);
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
    connect(player->mediaPlayer,&QMediaPlayer::metaDataAvailableChanged,this,&VideoCut::getMediaInfo);
    connect(player->rangeRect,&RangeRect::rangeChanged,this,&VideoCut::onRangeChanged);
}

void VideoCut::getCutRange(int &x,int &y,int &width,int &height)
{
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
        x = 0;
        y = 0;
        width = videoWidth;
        height = videoHeight;
        return;
    }

    //qDebug()<<_left<<_right<<_top<<_bottom;

    x = qRound((_left - _videoRect.left()) * _ratio);
    y = qRound((_top - _videoRect.top()) * _ratio);
    width  = qRound((_right - _left) * _ratio);
    height = qRound((_bottom - _top) * _ratio);
}

void VideoCut::getMediaInfo(bool av)
{    
    if (av)
    {
        //视频帧率
        //double _fps = player->mediaPlayer->metaData( QMediaMetaData::VideoFrameRate).toDouble();

        //视频大小
        QSize _size = player->mediaPlayer->metaData( QMediaMetaData::Resolution).toSize();
        widthEdit->setText(QString::number(_size.width()));
        heightEdit->setText(QString::number(_size.height()));
        xEdit->setText("0");
        yEdit->setText("0");

        videoWidth = _size.width();
        videoHeight = _size.height();
    }
    else
    {
        qDebug()<<"媒体meta数据不能获取";
        videoWidth = -1;
        videoHeight = -1;
    }
}

void VideoCut::replyButtonPressed()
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
        QString _outputFile = QString();

        QStringList _arguments;

        //输入视频文件
        _arguments.append("-i");
        _arguments.append( _inputFile);

        //开始时间/结束时间
        _arguments.append("-ss");
        _arguments.append(_startTimeStr);
        _arguments.append("-to");
        _arguments.append(_endTimeStr);

        //画面剪切
        if (checkbox->checkState() == Qt::Checked)
        {
            QString _cropString = "crop=";
            _cropString += widthEdit->text().trimmed();
            _cropString += ":";
            _cropString += heightEdit->text().trimmed();
            _cropString += ":";
            _cropString += xEdit->text().trimmed();
            _cropString += ":";
            _cropString += yEdit->text().trimmed();

            _arguments.append("-vf");
            _arguments.append(_cropString);
        }
        else
        {
            //复制视频文件,-c参数与-vf不能同时使用
            _arguments.append("-c");
            _arguments.append("copy");
        }

        //qDebug()<<_startTimeStr<<_endTimeStr;

        /*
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
        */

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

void VideoCut::onStateChanged(int state)
{
    QObject *_sender = sender();

    if (_sender == checkbox)
    {
        if (state == Qt::Unchecked)
        {
            widthEdit->setEnabled(false);
            heightEdit->setEnabled(false);
            xEdit->setEnabled(false);
            yEdit->setEnabled(false);

            player->rangeRect->setVisible(false);

            checkbox->setText("剪切画面");
        }

        if (state == Qt::Checked)
        {
            /*
            widthEdit->setEnabled(true);
            heightEdit->setEnabled(true);
            xEdit->setEnabled(true);
            yEdit->setEnabled(true);
            */

            player->rangeRect->setVisible(true);
            checkbox->setText("剪切画面(可拖动边界更改位置及大小)");

            if (videoWidth > 0 && videoHeight > 0)
            {
                int _x,_y,_width,_height;
                getCutRange(_x,_y,_width,_height);

                xEdit->setText(QString::number(_x));
                yEdit->setText(QString::number(_y));
                widthEdit->setText(QString::number(_width));
                heightEdit->setText(QString::number(_height));
            }
        }
    }
}

void VideoCut::onRangeChanged()
{
    if (videoWidth > 0 && videoHeight > 0)
    {
        int _x,_y,_width,_height;
        getCutRange(_x,_y,_width,_height);

        xEdit->setText(QString::number(_x));
        yEdit->setText(QString::number(_y));
        widthEdit->setText(QString::number(_width));
        heightEdit->setText(QString::number(_height));
    }
}

void VideoCut::replyProcessFinished(int code,QProcess::ExitStatus status)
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

void VideoCut::replyReadyReadStandardOutput()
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

void VideoCut::paintEvent(QPaintEvent*)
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

    //视频宽度
    widthLabel->setGeometry(10,convertButton->geometry().top(),50,_convertHeight);
    widthEdit->setGeometry(widthLabel->geometry().right() + 5,widthLabel->geometry().top()+10,50,_convertHeight - 20);

    //视频高度
    heightLabel->setGeometry(widthEdit->geometry().right() + 20,widthLabel->geometry().top(),50,_convertHeight);
    heightEdit->setGeometry(heightLabel->geometry().right() + 5,heightLabel->geometry().top()+10,50,_convertHeight - 20);

    //起始x
    xLabel->setGeometry(heightEdit->geometry().right() + 20,heightLabel->geometry().top(),40,_convertHeight);
    xEdit->setGeometry(xLabel->geometry().right() + 5,xLabel->geometry().top()+10,50,_convertHeight - 20);

    //起始y
    yLabel->setGeometry(xEdit->geometry().right() + 20,xLabel->geometry().top(),40,_convertHeight);
    yEdit->setGeometry(yLabel->geometry().right() + 5,yLabel->geometry().top()+10,50,_convertHeight - 20);

    //是否剪切画面
    checkbox->setGeometry(heightLabel->geometry().left() + 20,widthLabel->geometry().top() - 20,250,20);
}

