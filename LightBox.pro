QT       += core gui multimedia multimediawidgets network webenginewidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

msvc {
QMAKE_CFLAGS += /utf-8
QMAKE_CXXFLAGS += /utf-8
}

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    drawscreen.cpp \
    extensiblewindow.cpp \
    fontpanel.cpp \
    globals.cpp \
    imageview.cpp \
    main.cpp \
    mainwindow.cpp \
    pages/addvideowatermark.cpp \
    #pages/convertvideoformat.cpp \
    pages/infomationtab.cpp \
    pages/mainpage.cpp \
    pages/removephotowatermask.cpp \
    pages/removevideowatermark.cpp \
    pages/screenrecord/audiocaptureprocess.cpp \
    pages/screenrecord/muxerprocess.cpp \
    pages/screenrecord/myglobals.cpp \
    pages/screenrecord/screencaptureprocess.cpp \
    pages/screenrecord/screenrecord.cpp \
    pages/shortcutpanel.cpp \
    pages/video2gif.cpp \
    pages/videocut.cpp \
    pages/videosnapshot.cpp \
    phototoolnavigation.cpp \
    player/customslider.cpp \
    player/patchwindow.cpp \
    player/playercontrolpanel.cpp \
    player/playerwindow.cpp \
    player/qplayer.cpp \
    player/rangerect.cpp \
    player/textitem.cpp \
    texteditwindow.cpp \
    toolbutton.cpp \
    toolnavigationpanel.cpp \
    videotoolnavigation.cpp

HEADERS += \
    drawscreen.h \
    extensiblewindow.h \
    fontpanel.h \
    globals.h \
    imageview.h \
    mainwindow.h \
    pages/addvideowatermark.h \
    #pages/convertvideoformat.h \
    pages/infomationtab.h \
    pages/mainpage.h \
    pages/removephotowatermask.h \
    pages/removevideowatermark.h \
    pages/screenrecord/audiocaptureprocess.h \
    pages/screenrecord/muxerprocess.h \
    pages/screenrecord/myglobals.h \
    pages/screenrecord/screencaptureprocess.h \
    pages/screenrecord/screenrecord.h \
    pages/shortcutpanel.h \
    pages/video2gif.h \
    pages/videocut.h \
    pages/videosnapshot.h \
    phototoolnavigation.h \
    player/customslider.h \
    player/patchwindow.h \
    player/playercontrolpanel.h \
    player/playerwindow.h \
    player/qplayer.h \
    player/rangerect.h \
    player/textitem.h \
    texteditwindow.h \
    toolbutton.h \
    toolnavigationpanel.h \
    videotoolnavigation.h



####################################opencv#########################################
INCLUDEPATH += C:/opencv/build/include

win32:CONFIG(release, debug|release): LIBS += -LC:/opencv/build/x64/vc15/lib/ -lopencv_world455
else:win32:CONFIG(debug, debug|release): LIBS += -LC:/opencv/build/x64/vc15/lib/ -lopencv_world455d
else:unix: LIBS += -LC:/opencv/build/x64/vc15/lib/ -lopencv_world455
####################################opencv#########################################



####################################FFMPEG#########################################
win32 {
    INCLUDEPATH += $$PWD/ffmpeg/include
    LIBS += -L$$PWD\ffmpeg\lib \
        -lavcodec \
        -lavdevice \
        -lavfilter \
        -lavformat \
        -lavutil \
        -lpostproc \
        -lswresample \
        -lswscale

    DEPENDPATH += $$PWD\ffmpeg\bin
    
    # 部署时复制FFmpeg DLL文件到输出目录
    COPY_FFMPEG_DLLS = avcodec-61.dll avdevice-61.dll avfilter-10.dll avformat-61.dll avutil-59.dll postproc-58.dll swresample-5.dll swscale-8.dll
    for(dll, COPY_FFMPEG_DLLS) {
        system(copy /Y "$$PWD\ffmpeg\bin\$$dll" $$OUT_PWD)
    }
    
    # 部署时复制FFmpeg可执行文件到输出目录
    system(copy /Y "$$PWD\ffmpeg\bin\ffmpeg.exe" $$OUT_PWD)
    system(copy /Y "$$PWD\ffmpeg\bin\ffplay.exe" $$OUT_PWD)
    system(copy /Y "$$PWD\ffmpeg\bin\ffprobe.exe" $$OUT_PWD)
}

INCLUDEPATH += C:\ffmpeg-7.1.1-full_build-shared\include

LIBS += -LC:\ffmpeg-7.1.1-full_build-shared\lib \
    -lavcodec \
    -lavdevice \
    -lavfilter \
    -lavformat \
    -lavutil \
    -lpostproc \
    -lswresample \
    -lswscale
####################################################################



QMAKE_PROJECT_DEPTH = 0


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RC_FILE = myapp.rc

RESOURCES += \
    resouces.qrc
