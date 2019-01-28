#-------------------------------------------------
#
# Project created by QtCreator 2018-08-20T09:12:54
#
#-------------------------------------------------

QT      += core gui widgets

TARGET   = coreterminal
TEMPLATE = app

VERSION  = 2.4.0

# Library section
unix:!macx: LIBS += -lcprime
unix:!macx: LIBS += -lqtermwidget5

# Disable warnings, enable threading support and c++11
CONFIG  += thread silent build_all c++11

# Disable Debug on Release
CONFIG(release):DEFINES += QT_NO_DEBUG_OUTPUT

# Definetion section
DEFINES += QT_DEPRECATED_WARNINGS
DEFINES += "HAVE_POSIX_OPENPT"

# Build section
BUILD_PREFIX = $$(CA_BUILD_DIR)

isEmpty( BUILD_PREFIX ) {
        BUILD_PREFIX = ./build
}

MOC_DIR       = $$BUILD_PREFIX/moc-qt5
OBJECTS_DIR   = $$BUILD_PREFIX/obj-qt5
RCC_DIR	      = $$BUILD_PREFIX/qrc-qt5
UI_DIR        = $$BUILD_PREFIX/uic-qt5

unix {
        isEmpty(PREFIX) {
                PREFIX = /usr
        }
        BINDIR = $$PREFIX/bin

        target.path = $$BINDIR

        desktop.path = $$PREFIX/share/applications/
        desktop.files = "*.desktop"

        icons.path = $$PREFIX/share/coreapps/icons/
        icons.files = icons/coreterminal.svg

        INSTALLS += target icons desktop
}


SOURCES += \
    main.cpp \
    coreterminal.cpp

HEADERS += \
    coreterminal.h

RESOURCES += \
    icons.qrc