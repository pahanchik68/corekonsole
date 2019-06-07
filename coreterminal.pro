TARGET   = coreterminal
TEMPLATE = app

QT      += core gui widgets

VERSION  = 2.6.0

# Library section
unix:!macx: LIBS += -lcprime
unix:!macx: LIBS += -lqtermwidget5

# Disable warnings, enable threading support and c++11
CONFIG  += thread silent build_all

# C++11
QMAKE_CXXFLAGS += -std=c++11

# Definetion section
DEFINES += QT_DEPRECATED_WARNINGS
DEFINES += "HAVE_POSIX_OPENPT"

SOURCES += coreterminal.cpp
SOURCES += ctermwidget.cpp
SOURCES += ctsettingsdialog.cpp
SOURCES += main.cpp
SOURCES += cttools.cpp
SOURCES += ttytabwidget.cpp
SOURCES += coreterminal.hpp

HEADERS += coreterminal.hpp
HEADERS += ctermwidget.hpp
HEADERS += ctsettingsdialog.hpp
HEADERS += global.hpp
HEADERS += cttools.hpp
HEADERS += ttytabwidget.hpp

RESOURCES += icons.qrc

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

        icons.path = /usr/share/icons/hicolor/scalable/apps/
        icons.files = icons/coreterminal.svg

        INSTALLS += target icons desktop
}
