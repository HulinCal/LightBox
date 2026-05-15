#ifndef MYGLOBALS_H
#define MYGLOBALS_H

#include "../../globals.h"

/**windows header**/
#include <dshow.h>

#include <QRect>
#include <QString>

/*是否在录屏*/
extern bool recording;

/*是否是区域录屏*/
extern bool rectRecording;

extern bool screenCapturing;
extern bool audioCapturing;
extern bool muxing;

/** ****************输入视频帧参数******************* **/
/*抓取到的源视频帧尺寸*/
extern int sourceWidth;
extern int sourceHeight;

/*视频一帧大小（byte单位）*/
extern int videoFrameSize;

/*视频源上下文*/
extern AVFormatContext	 *videoSourceFormatContext;

/*视频源解码器及解码器上下文*/
extern AVCodec               *videoSourceCodec;
extern AVCodecContext    *videoSourceCodecContext;

/*视频帧变换*/
extern SwsContext           *videoSwsContext;
/** ****************输入视频帧参数******************* **/


/** ****************音频源参数******************* **/
/*音频源上下文*/
extern AVFormatContext	 *audioSourceFormatContext;

/*音频源解码器及解码器上下文*/
extern AVCodec               *audioSourceCodec;
extern AVCodecContext    *audioSourceCodecContext;

/*音频帧变换*/
extern SwrContext           *audioSwrContext;
/** ****************源音频帧参数******************* **/


/** ****************输出视频编码参数***************** **/
/*帧的序号-表示了播放的先后顺序*/
extern int64_t videoFrameIndex;
extern int64_t audioFrameIndex;

/*视频和音频流的序号（视频流是0，音频流是1）*/
extern int videoOutputStreamIndex;
extern int audioOutputStreamIndex;

/*视频编码器和视频编码器上下文*/
extern AVCodec               *videoEncodeCodec;
extern AVCodecContext     *videoEncodeCodecContext;

/*音频编码器和音频编码器上下文*/
extern AVCodec               *audioEncodeCodec;
extern AVCodecContext     *audioEncodeCodecContext;

/*输出文件上下文*/
extern AVFormatContext    *outputFormatContext;

/*视频帧缓存 - 使用AVAudioFifo替代已弃用的AVFifoBuffer*/
extern AVAudioFifo          *videoFifoBuffer;

/*编码frame size(一般是1024)*/
extern int                        audioEncodeFrameSize;
/** ****************输出视频编码参数**************** **/

/** ****************音频编码参数******************* **/
/*音频帧缓存*/
extern AVAudioFifo          *audioFifoBuffer;
/** ****************音频编码参数******************* **/
#endif // MYGLOBALS_H
