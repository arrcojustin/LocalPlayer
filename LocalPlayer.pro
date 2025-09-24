QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ffmpegthread.cpp \
    main.cpp \
    localplayer.cpp \
    videowindow.cpp

HEADERS += \
    ffmpegthread.h \
    localplayer.h \
    videowindow.h

FORMS += \
    localplayer.ui

TRANSLATIONS += \
    LocalPlayer_zh_CN.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

win32: {
    FFMPEG_HOME=G:\C++\LocalPlayer\LocalPlayer\ffmpeg

    INCLUDEPATH += $$FFMPEG_HOME/include

    LIBS +=  -L$$FFMPEG_HOME/lib \
             $$FFMPEG_HOME/lib/avcodec.lib \
             $$FFMPEG_HOME/lib/avdevice.lib \
             $$FFMPEG_HOME/lib/avfilter.lib \
             $$FFMPEG_HOME/lib/avformat.lib \
             $$FFMPEG_HOME/lib/avutil.lib \
             $$FFMPEG_HOME/lib/swresample.lib \
             $$FFMPEG_HOME/lib/swscale.lib
}
