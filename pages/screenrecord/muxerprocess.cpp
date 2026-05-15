#include "muxerprocess.h"

MuxerProcess::MuxerProcess(QObject *parent)
    : QObject{parent}
{
    runing = false;
}

void MuxerProcess::start()
{
    runing = true;

    mutex.lock();
    videoFrameIndex = 0;
    audioFrameIndex = 0;
    mutex.unlock();

    videoCurrentPTS = 0;
    audioCurrentPTS = 0;

    mux();
}

void MuxerProcess::stop()
{
    qDebug()<<"Muxer received stop signal!";
    runing = false;
}

void MuxerProcess::mux()
{
    int _cts = -1;
    AVFrame *_yuvFrame = av_frame_alloc();
    uint8_t   *_yuvBuffer  = (uint8_t *)av_malloc(videoFrameSize);
    av_image_fill_arrays(_yuvFrame->data, _yuvFrame->linesize, _yuvBuffer, AV_PIX_FMT_YUV420P, sourceWidth, sourceHeight, 1);

    AVPacket packet;
    av_init_packet(&packet);

    while(1){
        mutex.lock();
        /*音频缓存是在抓取开始后才创建*/
        if (audioFifoBuffer == nullptr || videoFifoBuffer == nullptr){
            qDebug()<<"音频或者视频缓存还没分配:"<<audioFifoBuffer<<videoFifoBuffer;
            av_packet_unref(&packet);
            mutex.unlock();
            continue;
        }

        /*接收到主程序的停止信号，如果全局recording还是true，那么发送合并结束信号，
         * 主程序接收到此信号后才能清理分配的资源
         */
        if (!this->runing){
            if (recording){
                if (!screenCapturing && !audioCapturing){
                    emit(muxingFinished());

                    qDebug()<<"emit muxer stop signal";

                    av_packet_unref(&packet);
                    av_frame_free(&_yuvFrame);
                    mutex.unlock();
                    break;
                }
            }

            av_packet_unref(&packet);
            mutex.unlock();
            continue;
        }

        //比较音频和视频流的播放时间
        _cts = av_compare_ts(videoCurrentPTS,outputFormatContext->streams[videoOutputStreamIndex]->time_base,
                                            audioCurrentPTS,outputFormatContext->streams[audioOutputStreamIndex]->time_base);

        /*如果视频流的播放时间小于音频流播放时间*/
        //qDebug()<<"cts:"<<_cts;
        //_cts = 1;
        if (_cts <= 0){
            if (av_audio_fifo_size(videoFifoBuffer) >= videoFrameSize){

                //从缓存中读出数据
                av_audio_fifo_read(videoFifoBuffer, (void**)&_yuvBuffer, videoFrameSize);

                //计算时间
                packet.pts = videoFrameIndex;
                packet.dts = videoFrameIndex;
                av_packet_rescale_ts(&packet, videoSourceCodecContext->time_base, outputFormatContext->streams[0]->time_base);

                //设置frame参数
                _yuvFrame->pts       = packet.pts;
                _yuvFrame->pkt_dts = packet.pts;
                _yuvFrame->width    = sourceWidth;
                _yuvFrame->height   = sourceHeight;
                _yuvFrame->format   = AV_PIX_FMT_YUV420P;

                videoCurrentPTS = packet.pts;

                //释放packet
                av_packet_unref(&packet);

                avcodec_send_frame(videoEncodeCodecContext,_yuvFrame);

                avcodec_receive_packet(videoEncodeCodecContext, &packet);

                av_interleaved_write_frame(outputFormatContext, &packet);

                avio_flush(outputFormatContext->pb);

                videoFrameIndex ++;
            }
        }
        else{
            qDebug()<<"av_audio_fifo_size";
            if (av_audio_fifo_size(audioFifoBuffer) >= audioEncodeFrameSize ){
                AVFrame *frame_mic = av_frame_alloc();
                frame_mic->nb_samples       = audioEncodeFrameSize;
#if LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 28, 100)
                av_channel_layout_copy(&frame_mic->ch_layout, &audioEncodeCodecContext->ch_layout);
#else
                frame_mic->channel_layout   = audioEncodeCodecContext->channel_layout;
#endif
                frame_mic->format               = audioEncodeCodecContext->sample_fmt;
                frame_mic->sample_rate        = audioEncodeCodecContext->sample_rate;

                frame_mic->pts = audioFrameIndex * audioEncodeFrameSize;
                audioFrameIndex ++;

                int ret = av_frame_get_buffer(frame_mic, 0);
                if (ret < 0){
                    qDebug()<<"av_frame_get_buffer错误!"<<getErrorMessage(ret);

                    av_packet_unref(&packet);
                    av_frame_free(&frame_mic);
                    av_frame_free(&_yuvFrame);
                    mutex.unlock();
                    break;
                }

                qDebug()<<"av_audio_fifo_read";
                ret = av_audio_fifo_read(audioFifoBuffer, (void **)frame_mic->data,audioEncodeFrameSize);

                if (ret < 0){
                    qDebug()<<"不能从音频流读取数据："<<getErrorMessage(ret)<<ret;
                    av_packet_unref(&packet);
                    av_frame_free(&frame_mic);
                    av_frame_free(&_yuvFrame);
                    mutex.unlock();
                    break;
                }

                AVPacket pkt_out_mic;
                av_init_packet(&pkt_out_mic);

                ret = avcodec_send_frame(audioEncodeCodecContext, frame_mic);
                if (ret != 0){
                    av_frame_free(&frame_mic);
                    av_packet_unref(&packet);
                    av_packet_unref(&pkt_out_mic);
                    mutex.unlock();
                    continue;
                }

                ret = avcodec_receive_packet(audioEncodeCodecContext, &pkt_out_mic);
                if (ret != 0 ){
                    av_frame_free(&frame_mic);
                    av_packet_unref(&packet);
                    av_packet_unref(&pkt_out_mic);
                    mutex.unlock();
                    continue;
                }

                pkt_out_mic.stream_index = audioOutputStreamIndex;

                audioCurrentPTS = pkt_out_mic.pts;

                ret = av_interleaved_write_frame(outputFormatContext, &pkt_out_mic);
                if (ret < 0){
                    qDebug()<<"音频编码错误！av_interleaved_write_frame";
                    av_frame_free(&frame_mic);
                    av_packet_unref(&packet);
                    av_packet_unref(&pkt_out_mic);
                    mutex.unlock();
                    continue;
                }

                av_packet_unref(&packet);
                av_frame_free(&frame_mic);
                av_packet_unref(&pkt_out_mic);
            }
        }

        mutex.unlock();
        QCoreApplication::processEvents();
    }

    av_packet_unref(&packet);
    av_frame_free(&_yuvFrame);
}
