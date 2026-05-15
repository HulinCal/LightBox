#ifndef GLOBALS_H
#define GLOBALS_H

#include <QList>
#include <QMutex>
#include <QString>
#include <QDir>
#include <QImage>
#include <QFileInfo>
#include <QMap>

#include <opencv2/opencv.hpp>

#include "toolbutton.h"

/**ffmpeg header**/
#ifdef	__cplusplus
extern "C"
{
#endif
#include "libavcodec/avcodec.h"
#include "libavformat/avformat.h"
#include "libswscale/swscale.h"
#include "libavdevice/avdevice.h"
#include "libavutil/audio_fifo.h"
#include "libavutil/imgutils.h"
#include "libswresample/swresample.h"
#include "libavutil\avassert.h"
#ifdef __cplusplus
}
#endif

extern int NAVIGATION_WIDTH; //左边导航栏的宽度和高度
extern int NAVIGATION_HEIGHT;
extern QString FILE_DIRECTORY;//文件存储路径

//在mainwindow的构造函数中初始化
extern QMap<QString,QString> gFontNameFontFamilyMap;//字体名与字体family
extern QMap<QString,QString> gFontFamilyFontFileMap;//字体名与字体文件名（ttc或者ttf文件）
extern QMap<QString,ToolButton*> gNameToolButtonMap;//工具名和工具按钮映射（工具名是唯一的)
extern QMap<QString,QString> gNameIconMap;//工具名和工具图标映射（工具名是唯一的）

/*
 * 将文件名是name的图片存储到dir的文件夹中，
 * 如果文件夹不存在，那么就创建此文件夹,
 * 图片文件类型由type指定
 */
void saveImageFile(QImage img,QString dir,QString name,QString type="jpg");

void convert_qimg_to_mat(QImage& src,cv::Mat& dst);

void convert_mat_to_qimg(const cv::Mat& src,QImage& dst);

//将QColor转换成16进制的字符串：RGB->#000000
QString convertRGB16Hex(QColor);


/**
 * @brief PacketQueue一个序列结束的标志，
 *      在FFMPEGPipeline的构造函数中初始化；
*/
extern AVPacket FLUSHPACKET;

/*工具类型*/
enum ToolType{
    RECORDSCREEN,   /*录屏*/
    VIDEO2GIF          /*视频转GIF*/
};


/*FFMPEG处理视频过程中的参数*/
typedef struct VideoProcParams{
    /*参数类型*/
    ToolType toolType;

    /*视频一帧大小*/
    int videoFrameSize;

    /*格式是YUV420每帧的大小*/
    int yuv420FrameSize;

    /*视频源上下文*/
    AVFormatContext	 *videoSourceFormatContext;

    /*视频源解码器及解码器上下文*/
    AVCodec               *videoSourceDecodeCodec;
    AVCodecContext    *videoSourceDecodeCodecContext;

    /*视频帧缓存 - 使用AVAudioFifo替代已弃用的AVFifoBuffer*/
    AVAudioFifo  *videoFifoBuffer;


    /** ****************输出文件参数******************* **/
    /*输出上下文*/
    AVFormatContext	 *outputFormatContext;

    /*输出视频解码器和解码器上下文*/
    AVCodec               *outputVideoEncodeCodec;
    AVCodecContext    *outputVideoEncodeCodecContext;
    /** ****************输出文件参数******************* **/

    /** *********视频帧格式变换*********** **/
    SwsContext           *videoSwsContext;
    /** *********视频帧格式变换*********** **/
}VideoProcParams;


/**
 * @brief
 *      创建处理视频过程中的参数
 * @param type
 *      参数类型
 *
 */
VideoProcParams* createVideoProcParams(ToolType type);

void releaseVideoProcParams(VideoProcParams **);


/********视频转GIF的全局参数**********/
extern VideoProcParams  *videoProcParamsVideo2Gif;

/*******输出FFMPEG的错误信息*********/
QString getErrorMessage(int res);

/**
 * 将秒数转换成字符串:"00:00:00"
 */
QString convertSecondToString(int);

/**
 *
 * 毫秒转换成字符串
 */
QString convertMillisecondToString(int);

#endif // GLOBALS_H
