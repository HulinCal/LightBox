#include "screencaptureprocess.h"

ScreenCaptureProcess::ScreenCaptureProcess(QObject *parent)
    : QObject{parent}
{
    capturing         = false;
    videoFrame      = nullptr;
    videoYUVFrame = nullptr;
    videoYUVBuffer = nullptr;
}

void ScreenCaptureProcess::start()
{
    qDebug()<<"录屏子线程开始";
    capturing = true;

    captureScreen();  
}

void ScreenCaptureProcess::stop()
{ 
    qDebug()<<"ScreenCapture received stop signal";
    capturing = false;
}

void ScreenCaptureProcess::release()
{
    if (videoFrame != nullptr)
        av_frame_free(&videoFrame);

    if (videoYUVFrame != nullptr)
        av_frame_free(&videoYUVFrame);

    if (videoYUVBuffer != nullptr)
        av_freep(&videoYUVBuffer);
}

void ScreenCaptureProcess::captureScreen()
{
    mutex.lock();

    int ret = 0;
    int number = 0;
    int _lineSize = 0;

    if (videoFrame == nullptr)
        videoFrame = av_frame_alloc();

    if (videoYUVFrame == nullptr)
        videoYUVFrame = av_frame_alloc();

    if (videoYUVBuffer == nullptr)
        videoYUVBuffer = (uint8_t *)av_malloc(videoFrameSize);

    //帧尺寸输出直接使用输入的尺寸
    av_image_fill_arrays(videoYUVFrame->data,videoYUVFrame->linesize,videoYUVBuffer,AV_PIX_FMT_YUV420P, sourceWidth, sourceHeight,1);
    _lineSize = sourceWidth * sourceHeight;

    AVPacket packet,outPacket;
    av_init_packet(&packet);
    av_init_packet(&outPacket);

    while (1){
        /*接收到主程序的停止信号，如果全局recording还是true，那么发送录屏结束信号，
         * 主程序接收到此信号后才能清理分配的资源
         */
        if (!capturing){
            if (recording){
                emit(capturingfinished());
                 qDebug()<<"emit screen capturing stoped signal!";

                av_packet_unref(&packet);
                 av_packet_unref(&outPacket);

                 release();
                 break;
            }
            continue;
        }

        av_packet_unref(&packet);
        av_packet_unref(&outPacket);

        if (av_read_frame(videoSourceFormatContext,&packet) < 0){
            av_packet_unref(&packet);
            av_packet_unref(&outPacket);
            continue;
        }

        ret = avcodec_send_packet(videoSourceCodecContext,&packet);
        if (ret >= 0){
            ret = avcodec_receive_frame(videoSourceCodecContext,videoFrame);
            if (ret == EAGAIN){
                av_packet_unref(&packet);
                av_packet_unref(&outPacket);
                continue;
            }
            else if (ret == AVERROR_EOF){
                av_packet_unref(&packet);
                av_packet_unref(&outPacket);
                break;
            }
            else if (ret < 0){
                qDebug()<<"Error during decoding";
                av_packet_unref(&packet);
                av_packet_unref(&outPacket);
            }
        }

        /*数据格式转化为AV_PIX_FMT_YUV420P，尺寸与源尺寸一致*/
        sws_scale(videoSwsContext, (const uint8_t* const*)videoFrame->data, videoFrame->linesize, 0, sourceHeight,videoYUVFrame->data,videoYUVFrame->linesize);


        /*写入帧缓存*/
        if (av_audio_fifo_space(videoFifoBuffer) >= videoFrameSize){
            av_audio_fifo_write(videoFifoBuffer, (void**)&videoYUVFrame->data[0], _lineSize);
            av_audio_fifo_write(videoFifoBuffer, (void**)&videoYUVFrame->data[1], _lineSize / 4);
            av_audio_fifo_write(videoFifoBuffer, (void**)&videoYUVFrame->data[2], _lineSize / 4);
        }

        number ++;

        QCoreApplication::processEvents();
    }

    mutex.unlock();
}


