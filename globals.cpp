#include "globals.h"
#include <QDebug>

int NAVIGATION_WIDTH = 130;
int NAVIGATION_HEIGHT = 40;
QString FILE_DIRECTORY = QString();

//在mainwindow的构造函数中初始化
QMap<QString,QString> gFontNameFontFamilyMap;//字体名与字体family
QMap<QString,QString> gFontFamilyFontFileMap;    //字体名与字体文件名（ttc或者ttf文件）
QMap<QString,ToolButton*> gNameToolButtonMap;//工具名和工具按钮映射（工具名是唯一的)
QMap<QString,QString> gNameIconMap;//工具名和工具图标映射（工具名是唯一的）


void saveImageFile(QImage img,QString dir,QString name,QString type)
{
    if (img.isNull())
        return;

    if (dir.isEmpty() || name.isEmpty())
        return;

    if (!QDir(dir).exists())
        QDir().mkdir(dir);

    QString _tmp = dir + "/" + name + "." + type;

    img.save(_tmp);
}

void convert_qimg_to_mat(QImage& src,cv::Mat& dst)
{
    int w,h;
    const uchar* d1;
    uchar *d2;
    if(src.isNull())
        return;

    switch(src.format())
    {
    case QImage::Format_RGB888:
        src = src.convertToFormat(QImage::Format_ARGB32);
        break;
    case QImage::Format_Indexed8:
        src = src.convertToFormat(QImage::Format_Grayscale8);
        break;
    }

    if (src.format() == QImage::Format_ARGB32 || src.format() == QImage::Format_RGB32){
        dst.create(src.height(),src.width(),CV_8UC3);
        for(h = 0;h < src.height();h ++){
            d1 = src.scanLine(h);
            d2 = dst.ptr(h);
            for(w = 0;w < src.width();w ++){
                *d2 = *d1;
                *(d2 + 1) = *(d1 + 1);
                *(d2 + 2) = *(d1 + 2);

                d1 += 4;
                d2 += 3;
            }
        }

        return;
    }

    if(src.format() == QImage::Format_Grayscale8){
        dst.create(src.height(),src.width(),CV_8UC1);
        for(h = 0;h < src.height();h ++){
            d1 = src.scanLine(h);
            d2 = dst.ptr(h);
            for(w = 0;w < src.width();w ++){
                *d2 = *d1;
                d1 ++;
                d2 ++;
            }
        }
        return;
    }
}

void convert_mat_to_qimg(const cv::Mat& src,QImage& dst)
{
    int w,h;
    const uchar *d1;
    uchar *d2;
    if(src.empty())
        return;

    if(src.type() == CV_8UC1){
        dst = QImage(src.cols,src.rows,QImage::Format_Grayscale8);
        for(h = 0;h < src.rows;h ++){
            d1 = src.ptr(h);
            d2 = dst.scanLine(h);
            for(w = 0;w < src.cols;w ++){
                *d2 = *d1;

                d1 ++;
                d2 ++;
            }
        }
        return;
    }

    if(src.type() == CV_8UC3){
        dst = QImage(src.cols,src.rows,QImage::Format_ARGB32);
        for(h = 0;h < src.rows;h ++){
            d1 = src.ptr(h);
            d2 = dst.scanLine(h);
            for(w = 0;w < src.cols;w ++){
                *d2 = *d1;
                *(d2 + 1) = *(d1 + 1);
                *(d2 + 2) = *(d1 + 2);
                *(d2 + 3) = 255;

                d1 += 3;
                d2 += 4;
            }
        }
        return;
    }
}

QString convertRGB16Hex(QColor _color)
{
     //r的rgb转化为16进制
     QString redStr = QString("%1").arg(_color.red(),2,16,QChar('0'));

     //g的rgb转化为16进制
     QString greenStr = QString("%1").arg(_color.green(),2,16,QChar('0'));

     //b的rgb转化为16进制
     QString blueStr = QString("%1").arg(_color.blue(),2,16,QChar('0'));

     //将各rgb的拼接在一起形成#000000
     QString hexStr = "#"+redStr+greenStr+blueStr;
     //返回hexStr
     return hexStr;
}


AVPacket FLUSHPACKET;

VideoProcParams  *videoProcParamsVideo2Gif = nullptr;

VideoProcParams* createVideoProcParams(ToolType type)
{
    VideoProcParams *vp = (VideoProcParams*)malloc(sizeof(VideoProcParams));
    if (vp == nullptr)
        return vp;

    vp->toolType = type;
    vp->videoFrameSize = 0;
    vp->yuv420FrameSize = 0;
    vp->videoSourceFormatContext = nullptr;
    vp->videoSourceDecodeCodec = nullptr;
    vp->videoSourceDecodeCodecContext = nullptr;
    vp->videoFifoBuffer = nullptr;

    vp->outputFormatContext = nullptr;
    vp->outputVideoEncodeCodec = nullptr;
    vp->outputVideoEncodeCodecContext = nullptr;

    vp->videoSwsContext = nullptr;

    return vp;
}

void releaseVideoProcParams(VideoProcParams **vpp)
{
    if(vpp == nullptr || *vpp == nullptr)
        return;

    VideoProcParams* _vp_ptr = *vpp;

    _vp_ptr->videoFrameSize = 0;
    _vp_ptr->yuv420FrameSize = 0;


    /**************视频帧获取端******************/
    if (_vp_ptr->videoSwsContext != nullptr){
        sws_freeContext(_vp_ptr->videoSwsContext);
        _vp_ptr->videoSwsContext = nullptr;
    }

    if (_vp_ptr->videoSourceDecodeCodecContext != nullptr)
        avcodec_free_context(&_vp_ptr->videoSourceDecodeCodecContext);

    if (_vp_ptr->videoSourceFormatContext != nullptr)
        avformat_close_input(&_vp_ptr->videoSourceFormatContext);
    /**************视频帧获取端******************/


    /******************输出端*******************/
    if (_vp_ptr->outputVideoEncodeCodecContext != nullptr)
        avcodec_free_context(&_vp_ptr->outputVideoEncodeCodecContext);

    if (_vp_ptr->outputFormatContext != nullptr){
        if (!(_vp_ptr->outputFormatContext->oformat->flags & AVFMT_NOFILE)){
            //avio_close(_vp_ptr->outputFormatContext->pb);//会奔溃，还不知道原因
        }
        avformat_free_context(_vp_ptr->outputFormatContext );
        _vp_ptr->outputFormatContext  = nullptr;
    }

    /*****************缓存*********************/
    if (_vp_ptr->videoFifoBuffer != nullptr)
        av_audio_fifo_free(_vp_ptr->videoFifoBuffer);
    /*****************缓存*********************/

    free(*vpp);
    *vpp = nullptr;
}

QString getErrorMessage(int res)
{
    char buf[1024] = {0};
    av_strerror(res,buf,sizeof(buf));
    return QString(buf);
}

QString convertSecondToString(int sec)
{
    //初始化选择的开始和结束时间
    int _hour = sec / 3600;
    int _min  = (sec - _hour * 3600)/ 60;
    int _sec   = sec  - _hour * 3600 - _min * 60;

    QString _timeStr = QString("%1").arg(_hour, 2, 10, QChar('0'));
    _timeStr += ":";
    _timeStr += QString("%1").arg(_min, 2, 10, QChar('0'));
    _timeStr += ":";
    _timeStr += QString("%1").arg(_sec, 2, 10, QChar('0'));

    return _timeStr;
}

QString convertMillisecondToString(int ms)
{
    QString _secStr = convertSecondToString(ms / 1000);
    return (_secStr + "." + QString::number(ms % 1000));
}
