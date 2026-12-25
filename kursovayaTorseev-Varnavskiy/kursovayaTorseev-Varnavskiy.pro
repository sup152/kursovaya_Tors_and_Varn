QT += core gui widgets multimedia multimediawidgets

CONFIG += c++17

SOURCES += \
    EqualizerWidget.cpp \
    Settings.cpp \
    WaveformLoader.cpp \
    main.cpp \
    MainWindow.cpp \
    Player.cpp \
    PlayerWidget.cpp \
    PlaylistModel.cpp \
    PlaylistWidget.cpp \
    FFmpegWrapper.cpp \
    FrameGrabber.cpp \
    WaveformWidget.cpp \
    EditorWidget.cpp \
    volumenormalizer.cpp

HEADERS += \
    EqualizerWidget.h \
    MainWindow.h \
    Player.h \
    PlayerWidget.h \
    PlaylistModel.h \
    PlaylistWidget.h \
    FFmpegWrapper.h \
    FrameGrabber.h \
    Settings.h \
    WaveformLoader.h \
    WaveformWidget.h \
    EditorWidget.h \
    volumenormalizer.h
