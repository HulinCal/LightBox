#include "myglobals.h"


bool recording                                                 = false;
bool rectRecording                                          = false;
bool screenCapturing                                        = false;
bool audioCapturing                                         = false;
bool muxing                                                    = false;
int sourceWidth                                                = 0;
int sourceHeight                                               = 0;
int videoFrameSize                                           = 0;
int videoOutputStreamIndex                               = 0;
int audioOutputStreamIndex                               = 0;
int audioEncodeFrameSize                                  = 0;
int64_t videoFrameIndex                                    = 0;
int64_t audioFrameIndex                                    = 0;

AVFormatContext	  *videoSourceFormatContext     = nullptr;
AVFormatContext	  *audioSourceFormatContext     = nullptr;

AVCodec              *videoSourceCodec                 = nullptr;
AVCodec              *audioSourceCodec                 = nullptr;

AVCodecContext   *videoSourceCodecContext       = nullptr;
AVCodecContext   *audioSourceCodecContext       = nullptr;

SwsContext         *videoSwsContext                    = nullptr;
SwrContext         *audioSwrContext                     = nullptr;

AVCodec             *videoEncodeCodec                  = nullptr;
AVCodec             *audioEncodeCodec                  = nullptr;
AVCodecContext   *videoEncodeCodecContext       = nullptr;
AVCodecContext   *audioEncodeCodecContext       = nullptr;
AVFormatContext  *outputFormatContext              = nullptr;
AVAudioFifo	     *videoFifoBuffer                       = nullptr;
AVAudioFifo         *audioFifoBuffer                       = nullptr;

