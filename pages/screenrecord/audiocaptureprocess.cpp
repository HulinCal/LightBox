#include "audiocaptureprocess.h"

AudioCaptureProcess::AudioCaptureProcess(QObject *parent)
    : QObject{parent}
{
    capturing = false;
}

void AudioCaptureProcess::start()
{
    qDebug()<<"录音子线程开始";
    capturing = true;

    captureAudio();
}

void AudioCaptureProcess::stop()
{    
    qDebug()<<"AudioCapture received stop signal!";
    capturing = false;
}

AVFrame* AudioCaptureProcess::AllocAudioFrame(AVCodecContext* c, int nbSamples)
{
    AVFrame *frame = av_frame_alloc();
    int ret;

    frame->format = c->sample_fmt;
    #if LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 28, 100)
    av_channel_layout_default(&frame->ch_layout, c->ch_layout.nb_channels);
#else
    frame->channel_layout = c->channel_layout ? c->channel_layout: AV_CH_LAYOUT_STEREO;
#endif
    frame->sample_rate = c->sample_rate;
    frame->nb_samples = nbSamples;

    if (nbSamples)
    {
        ret = av_frame_get_buffer(frame, 0);
        if (ret < 0)
        {
            qDebug() << "av_frame_get_buffer failed";
            return nullptr;
        }
    }
    return frame;
}

void AudioCaptureProcess::captureAudio()
{
    mutex.lock();

    int ret = -1;

    //编码器的frame size
    int _sampleNumber = audioEncodeFrameSize;
    if (_sampleNumber == 0)
        _sampleNumber = 1024;

    int dstNbSamples, maxDstNbSamples;
    maxDstNbSamples = dstNbSamples = av_rescale_rnd(_sampleNumber,
                                                    audioEncodeCodecContext->sample_rate,
                                                    audioSourceCodecContext->sample_rate,
                                                    AV_ROUND_UP);

    AVPacket packet;
    av_init_packet(&packet);

    AVFrame *_rawFrame = av_frame_alloc();
    AVFrame *_newFrame = AllocAudioFrame(audioEncodeCodecContext, _sampleNumber);

    while (1){
        /*接收到主程序的停止信号，如果全局recording还是true，那么发送录屏结束信号，
         * 主程序接收到此信号后才能清理分配的资源
         */
        if (!capturing){
            if (recording){
                emit(capturingfinished());
                qDebug()<<"emit audio capturing stoped signal!";
                break;
            }

            av_packet_unref(&packet);
            continue;
        }

        if (av_read_frame(audioSourceFormatContext,&packet) < 0){
            av_packet_unref(&packet);
            qDebug()<<"不能读取音频信号：av_read_frame";
            continue;
        }

        if (packet.stream_index != 0){
            av_packet_unref(&packet);
            qDebug()<<"读取的音频信号不是正确的：av_read_frame";
            continue;
        }

        ret = avcodec_send_packet(audioSourceCodecContext,&packet);
        if (ret != 0){
            av_packet_unref(&packet);
            continue;
        }

        ret = avcodec_receive_frame(audioSourceCodecContext,_rawFrame);
        if (ret != 0){
            av_packet_unref(&packet);
            continue;
        }

        //1152->22050
        dstNbSamples = av_rescale_rnd(swr_get_delay(audioSwrContext, audioSourceCodecContext->sample_rate) + _rawFrame->nb_samples,
                                      audioEncodeCodecContext->sample_rate, audioSourceCodecContext->sample_rate, AV_ROUND_UP);

        if (dstNbSamples > maxDstNbSamples)
        {
            av_freep(&_newFrame->data[0]);
            //nb_samples*nb_channels*Bytes_sample_fmt
#if LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 28, 100)
            ret = av_samples_alloc(_newFrame->data, _newFrame->linesize, 0, dstNbSamples, audioEncodeCodecContext->sample_fmt, 1);
#else
            ret = av_samples_alloc(_newFrame->data, _newFrame->linesize, audioEncodeCodecContext->channels, dstNbSamples, audioEncodeCodecContext->sample_fmt, 1);
#endif
            if (ret < 0){
                qDebug() << "av_samples_alloc failed";
                av_packet_unref(&packet);
                av_frame_free(&_rawFrame);
                av_frame_free(&_newFrame);
                return;
            }
            maxDstNbSamples = dstNbSamples;
            audioEncodeCodecContext->frame_size = dstNbSamples;
            audioEncodeFrameSize = _newFrame->nb_samples;
        }


        //为音频分配内存（音频还未转换）
        if (audioFifoBuffer == nullptr)
#if LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 28, 100)
            audioFifoBuffer = av_audio_fifo_alloc(audioEncodeCodecContext->sample_fmt,
                                                                  audioEncodeCodecContext->ch_layout.nb_channels,
                                                                  30 * _sampleNumber);
#else
            audioFifoBuffer = av_audio_fifo_alloc(audioEncodeCodecContext->sample_fmt,
                                                                  audioEncodeCodecContext->channels,
                                                                  30 * _sampleNumber);
#endif

        _newFrame->nb_samples = swr_convert(audioSwrContext, _newFrame->data, dstNbSamples,
                                                                  (const uint8_t **)_rawFrame->data,
                                                                  _rawFrame->nb_samples);
        if (_newFrame->nb_samples < 0){
            qDebug() << "audio swr_convert failed";
            av_packet_unref(&packet);
            av_frame_free(&_rawFrame);
            av_frame_free(&_newFrame);
            return;
        }
        qDebug()<<"av_audio_fifo_space";
        int _space = av_audio_fifo_space(audioFifoBuffer);
        if (_space >= _newFrame->nb_samples){
            qDebug()<<"av_audio_fifo_write";
            ret = av_audio_fifo_write(audioFifoBuffer, (void **)_newFrame->data, _newFrame->nb_samples);
            if (ret < _newFrame->nb_samples){
                qDebug() << "av_audio_fifo_write error!";
                av_packet_unref(&packet);
                av_frame_free(&_rawFrame);
                av_frame_free(&_newFrame);
                return;
            }
        }

        av_packet_unref(&packet);

        QCoreApplication::processEvents();
    }

    av_frame_free(&_rawFrame);
    av_frame_free(&_newFrame);

    mutex.unlock();
}
