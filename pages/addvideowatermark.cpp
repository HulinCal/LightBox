#include "addvideowatermark.h"

AddVideoWaterMark::AddVideoWaterMark(QWidget *parent)
    : QWidget{parent}
{
    filename = QString();
    photoFileName = QString();

    QFont ft;
    ft.setPointSize(12);

    openVideoButton = new QPushButton("打开视频",this);
    connect(openVideoButton,&QPushButton::pressed,this,&AddVideoWaterMark::onButtonPressed);

    convertButton = new QPushButton("处 理",this);
    connect(convertButton,&QPushButton::pressed,this,&AddVideoWaterMark::onButtonPressed);
    convertButton->setFont(ft);
    convertButton->setStyleSheet("QPushButton{border:1px  groove rgb(10,150,250);"
                               "border-radius:4px;background-color:rgb(10,150,255);"
                               "color:white;}"
                               "QPushButton:hover{background-color:rgb(0,100,200);}"
                               );

    player = new QPlayer(this);
    connect(player->mediaPlayer,&QMediaPlayer::metaDataAvailableChanged,this,&AddVideoWaterMark::getMediaInfo);

    //文字和视频选择按钮
    textCheckBox   = new QCheckBox("文字水印",this);
    photoCheckBox = new QCheckBox("图片水印",this);
    connect(textCheckBox,&QCheckBox::stateChanged,this,&AddVideoWaterMark::onCheckBoxStateChanged);
    connect(photoCheckBox,&QCheckBox::stateChanged,this,&AddVideoWaterMark::onCheckBoxStateChanged);
    textCheckBox->setEnabled(false);
    photoCheckBox->setEnabled(false);

    //水印文字属性
    fontPanel = new FontPanel(this);
    connect(fontPanel->sizeSlider,&QSlider::valueChanged,this,&AddVideoWaterMark::onSliderValueChanged);
    connect(fontPanel->alphaSlider,&QSlider::valueChanged,this,&AddVideoWaterMark::onSliderValueChanged);
    connect(fontPanel->familyComboBox,&QComboBox::currentTextChanged,this,&AddVideoWaterMark::onComboBoxTextChanged);
    connect(fontPanel,&FontPanel::colorChanged,this,&AddVideoWaterMark::onColorChanged);
    fontPanel->hide();

    //水印图片属性
    photoPanel = new FontPanel(this);
    photoPanel->hideComboBox();
    connect(photoPanel->sizeSlider,&QSlider::valueChanged,this,&AddVideoWaterMark::onSliderValueChanged);
    connect(photoPanel->alphaSlider,&QSlider::valueChanged,this,&AddVideoWaterMark::onSliderValueChanged);
    connect(photoPanel->colorButton,&QPushButton::pressed,this,&AddVideoWaterMark::onButtonPressed);
    photoPanel->hide();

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

    //更改目录按钮
    outputDirButton = new QPushButton("更改路径",this);
    outputDirButton->setEnabled(false);
    ft.setPointSize(12);
    outputDirButton->setFont(ft);
    outputDirButton->setStyleSheet("QPushButton{border:1px  groove gray;border-radius:4px;}"
                                                 "QPushButton:hover{border:0px;background-color:rgb(10,150,250);color:white;}"
                                                 );
    connect(outputDirButton,SIGNAL(pressed()),this,SLOT(onButtonPressed()));

    //打开路径按钮
    openDirButton = new QPushButton("打开路径",this);
    openDirButton->setFont(ft);
    openDirButton->setStyleSheet("QPushButton{border:1px  groove gray;border-radius:4px;}"
                                                 "QPushButton:hover{border:0px;background-color:rgb(10,150,250);color:white;}"
                                                 );
    connect(openDirButton,SIGNAL(pressed()),this,SLOT(onButtonPressed()));

    //process
    process = new QProcess(this);
    process->setProcessChannelMode(QProcess::MergedChannels);
    connect(process,SIGNAL(finished(int,QProcess::ExitStatus)),this,SLOT(onProcessFinished(int,QProcess::ExitStatus)));
    connect(process,&QProcess::readyReadStandardOutput,this,&AddVideoWaterMark::onReadyReadStandardOutput);

    tipLabel = new QLabel(this);
    tipLabel->setText("说明：双击可更改文字，鼠标放置边缘可移动位置！");

    progressLabel = new QLabel("",this);
}

void AddVideoWaterMark::onButtonPressed()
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

          if (textCheckBox->isChecked())
            player->textItem->setVisible(true);

          textCheckBox->setEnabled(true);
          photoCheckBox->setEnabled(true);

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
        //如果已经在运行，那么先停止
        if (process->isOpen())
            process->write("q");

        process->kill();

        processOutput.clear();
        progressLabel->setText("0%");

        //参数例子(成功)
        //ffmpeg -i 1.mp4 -vf delogo=x=300:y=10:w=80:h=30:show=0 out1.mp4

        //添加文字水印命令(成功)
        //颜色可以用16进制表示：0xFFFF00或者加#：#FFFF00
        //ffmpeg -i 1.mp4 -vf "drawtext=fontsize=30:fontfile=msyhbd.ttc:text=胡12sdfs:fontcolor=green:alpha=0.1:box=1:boxcolor=yellow" -y output.mp4

        //添加图片水印命令(成功)
        //ffmpeg -i 1.mp4 -i 2.bmp -filter_complex "[1]format=rgba,colorchannelmixer=aa=0.1,scale=iw*0.5:-1[logo];[0][logo]overlay=15:10" -c:a copy video.mp4

        //同时添加文字和图片水印命令(成功)
        //ffmpeg -i 1.mp4 -i 2.bmp -filter_complex "[1]format=rgba,colorchannelmixer=aa=0.1,scale=iw*0.5:-1[logo];[0][logo]overlay=15:10:format=auto,drawtext=fontfile=wryh.ttf:text='sample':x=20:y=15:fontcolor=white@1:fontsize=15:fontcolor=white:bordercolor=black:borderw=0.51,format=yuv420p" -c:a copy video.mp4

        QString _program = "ffmpeg.exe";
        QString _inputFile = this->filename;
        QString _outputFile = QString();

        QStringList _arguments;

        //输入视频文件
        _arguments.append("-i");
        _arguments.append( _inputFile);

        if (textCheckBox->isChecked())
        {
            //字体大小
            int _fontSize;
            getMarkRangeAndText(markX,markY,_fontSize,markText);
            _fontSize = 0.9 * _fontSize;

            //drawtext的参数
            QString _fontFile = "fonts/" + gFontFamilyFontFileMap[player->textItem->font.family()];
            QString _color = convertRGB16Hex(player->textItem->color);
            double _alpha = fontPanel->alphaSlider->value() / 100.0;
            QString _drawtextStr = "drawtext=fontsize=%1:" //字体大小
                                                "fontfile=%2:"                   //字体
                                                "x=%3:"                           //位置
                                                "y=%4:"
                                                "text=%5:"                     //文字内容
                                                "fontcolor=%6:"          //字体颜色
                                                "alpha=%7:"                //透明度
                                                "box=0:boxcolor=yellow";
            _drawtextStr  = _drawtextStr.arg(_fontSize).arg(_fontFile);
            _drawtextStr  = _drawtextStr.arg(markX).arg(markY);
            _drawtextStr  = _drawtextStr.arg(markText).arg(_color);
            _drawtextStr  = _drawtextStr.arg(_alpha);

            _arguments.append("-vf");
            _arguments.append( _drawtextStr);
        }

        if (photoCheckBox->isChecked())
        {
            //"[1]format=rgba,colorchannelmixer=aa=0.1,scale=iw*0.5:-1[logo];[0][logo]overlay=15:10" -c:a copy video.mp4
            //获取水印图位置信息
            int _markX,_markY;
            double _sizeRatio;
            getPhotoMarkRage(_markX,_markY,_sizeRatio);

            //水印图
            _arguments.append("-i");
            _arguments.append(this->photoFileName);

            //混合参数
            double _alpha = player->pixmapItem->opacity();//透明度
            QString _comStr = "[1]format=rgba,colorchannelmixer=aa=%1," //透明度
                                          "scale=iw*%2:-1[logo];" //放大倍数
                                          "[0][logo]overlay=%3:%4"; //水印位置;
            _comStr  = _comStr.arg(_alpha).arg(_sizeRatio).arg(_markX).arg(_markY);

            _arguments.append("-filter_complex");
            _arguments.append( _comStr);
        }

        //编解器--直接复制
        _arguments.append("-c:a");
        _arguments.append("copy");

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


    //打开文件路径
    if (_sender == openDirButton){
        QString _dir = outputDirEdit->text().trimmed();
        QDesktopServices::openUrl(QUrl::fromLocalFile(_dir));
    }

    //导入水印图
    if (_sender == photoPanel->colorButton)
    {
        //选择视频文件
      QString _filename = QFileDialog::getOpenFileName(this,tr("选择图片"),".",tr("图片格式(*.jpg *.png *.bmp *.*)"));
       if (!_filename.isEmpty())
       {
           this->photoFileName = _filename;

           player->pixmapItem->setPixmap(QPixmap(_filename));
       }
    }
}

void AddVideoWaterMark::getMediaInfo(bool av)
{
    if (av)
    {
        //视频帧率
        //double _fps = player->mediaPlayer->metaData( QMediaMetaData::VideoFrameRate).toDouble();

        //视频大小
        QSize _size = player->mediaPlayer->metaData( QMediaMetaData::Resolution).toSize();
        videoWidth = _size.width();
        videoHeight = _size.height();

        //double _rate = player->mediaPlayer->metaData( QMediaMetaData::VideoFrameRate).toDouble();
    }
    else
    {
        qDebug()<<"媒体meta数据不能获取";
        videoWidth = -1;
        videoHeight = -1;
    }
}

void AddVideoWaterMark::getMarkRangeAndText(int &x,int &y,int &fontsize,QString &text)
{
    x = 0;
    y = 0;
    fontsize = 10;

    if (videoWidth < 0 || videoHeight < 0)
        return;

    //视频位置、文字位置：注意视频位置不能用pos
    QRectF _videoRect = player->videoItem->boundingRect();
    QPointF _textPos    = player->textItem->pos();

    //视频实际大小与显示的大小比值
    float _ratio = videoWidth / _videoRect.width();

    //位置x,y
    x = qRound((_textPos.x() - _videoRect.left() + 2) * _ratio);
    y = qRound((_textPos.y() - _videoRect.top() + 2) * _ratio);

    //文字内容
    text = player->textItem->text;

    //字体大小
    //fontsize = _ratio * player->textItem->font.pointSize();
    fontsize = _ratio * player->textItem->rect.height();
}

void AddVideoWaterMark::getPhotoMarkRage(int &x,int &y,double &ratio)
{
    x = 0;
    y = 0;

    if (videoWidth < 0 || videoHeight < 0)
        return;

    //视频位置、图片位置：注意视频位置不能用pos
    QRectF _videoRect = player->videoItem->boundingRect();
    QPointF _photoPos    = player->pixmapItem->pos();

    //视频实际大小与显示的大小比值
    float _ratio = videoWidth / _videoRect.width();

    //位置x,y
    x = qRound((_photoPos.x() - _videoRect.left() + 0.5) * _ratio);
    y = qRound((_photoPos.y() - _videoRect.top() + 0.5) * _ratio);

    ratio = _ratio * player->pixmapItem->scale();
}

void AddVideoWaterMark::onProcessFinished(int code,QProcess::ExitStatus status)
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

void AddVideoWaterMark::onReadyReadStandardOutput()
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

void AddVideoWaterMark::onCheckBoxStateChanged(int state)
{
    //暂时只能使用一个
    QCheckBox *_cb = dynamic_cast<QCheckBox*>(sender());

    //没有打开视频
    if (filename.isEmpty())
        return;

    if (state == Qt::Checked)
    {
        if (_cb == textCheckBox)
            photoCheckBox->setChecked(false);

        if (_cb == photoCheckBox)
            textCheckBox->setChecked(false);
    }

    if (!filename.isEmpty())
    {
        if (textCheckBox->isChecked())
        {
            fontPanel->show();

            player->textItem->setVisible(true);
            player->textItem->changeFontSize(fontPanel->sizeSlider->value());
        }
        else
        {
            fontPanel->hide();
            player->textItem->setVisible(false);
        }

        if (photoCheckBox->isChecked())
        {
            photoPanel->show();
            player->pixmapItem->setVisible(true);
        }
        else
        {
            photoPanel->hide();
            player->pixmapItem->setVisible(false);
        }
    }
}

void AddVideoWaterMark::onSliderValueChanged(int val)
{
    if (filename.isEmpty())
        return;

    QSlider *_slider = dynamic_cast<QSlider*>(sender());

    if (_slider == fontPanel->sizeSlider)
        player->textItem->changeFontSize(val);

    if (_slider == fontPanel->alphaSlider)
    {
        int _min = fontPanel->alphaSlider->minimum();
        int _max = fontPanel->alphaSlider->maximum();
        player->textItem->changeFontAlpha(255.0 * val/(_max - _min));
    }

    //sizeSlider的范围是1-100，初始设置为30
    if (_slider == photoPanel->sizeSlider)
        player->pixmapItem->setScale(val / 30.0);

    //alphaSlider的范围是0-100，初始设置为100
    if (_slider == photoPanel->alphaSlider)
        player->pixmapItem->setOpacity(val / 100.0);
}

void AddVideoWaterMark::onColorChanged(QColor c)
{
    player->textItem->changeFontColor(c);
}

void AddVideoWaterMark::onComboBoxTextChanged(QString text)
{
    QObject *_sender = sender();

    text = text.trimmed();

    if (_sender == fontPanel->familyComboBox)
        player->textItem->changeFontFamily(gFontNameFontFamilyMap[text]);
}

void AddVideoWaterMark::paintEvent(QPaintEvent*)
{
    int _internal = 10;
    int _openHeight = 30;
    int _convertHeight = 40;

    openVideoButton->setGeometry(20,10,100,_openHeight);

    //文字或者图片选择
    textCheckBox->setGeometry(openVideoButton->geometry().right() + 30,
                              openVideoButton->geometry().top(),80,_openHeight);
    photoCheckBox->setGeometry(textCheckBox->geometry().right() + 5,
                              textCheckBox->geometry().top(),textCheckBox->width(),
                              textCheckBox->height());

    //水印属性调整
    fontPanel->setGeometry(photoCheckBox->geometry().right() + 5,
                              photoCheckBox->geometry().top(),500,
                              photoCheckBox->height());
    photoPanel->setGeometry(photoCheckBox->geometry().right() + 5,
                              photoCheckBox->geometry().top(),500,
                              photoCheckBox->height());

    //播放器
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
