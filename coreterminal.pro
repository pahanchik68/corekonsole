#-------------------------------------------------
#
# Project created by QtCreator 2018-11-17T09:12:54
#
#-------------------------------------------------

QT      += core gui widgets serialport

TARGET   = coreterminal
TEMPLATE = app

VERSION  = 4.2.0

# Library section
unix:!macx: LIBS += -lcprime-widgets
unix:!macx: LIBS += -lcprime-core
unix:!macx: LIBS += -lqtermwidget5

# thread - Enable threading support
# silent - Do not print the compilation syntax
CONFIG  += thread silent link_pkgconfig

# Disable QDebug on Release build
CONFIG(release, debug|release):DEFINES += QT_NO_DEBUG_OUTPUT

# Warn about deprecated features
DEFINES += QT_DEPRECATED_WARNINGS
# Disable all deprecated features before Qt 5.15
DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x051500

# Build section
BUILD_PREFIX = $$(CA_BUILD_DIR)

isEmpty( BUILD_PREFIX ) {
	BUILD_PREFIX = ./build
}

qtermver = $$system(pkg-config --modversion qtermwidget5)

!isEmpty( qtermver ) {
	VERSIONS = $$split( qtermver, "." )

	V1 = $$member( VERSIONS, 0 )
	V2 = $$member( VERSIONS, 1 )
	V3 = $$member( VERSIONS, 2 )

	lessThan( V1, 0 ) | lessThan( V2, 8 ) | lessThan( V3, 0 ) {
		warning( "Found an old version of QTermWidget5 ($$qtermver)." )
		warning( "Some functionality will be missing." )
		DEFINES += OLD_QTERMWIDGET
	}
	else {
		message( "Using QTermWidget5, version $$qtermver" )
	}
}
else {
	error( "Please install the QTermWidget package." )
}

MOC_DIR       = $$BUILD_PREFIX/moc-qt5
OBJECTS_DIR   = $$BUILD_PREFIX/obj-qt5
RCC_DIR	      = $$BUILD_PREFIX/qrc-qt5
UI_DIR        = $$BUILD_PREFIX/uic-qt5

# C++17 Support for Qt5
QMAKE_CXXFLAGS += -std=c++17

unix {
		isEmpty(PREFIX) {
				PREFIX = /usr
		}
		BINDIR = $$PREFIX/bin
                DEFINES += VERSION_TEXT=\"\\\"$${VERSION}\\\"\"

		target.path = $$BINDIR

        DEFINES += VERSION_TEXT=\"\\\"$${VERSION}\\\"\"
        DEFINES += PREFIX_PATH=\"\\\"$${PREFIX}\\\"\"

		desktop.path = $$PREFIX/share/applications/
		desktop.files = "org.cubocore.CoreTerminal.desktop"

		icons.path = $$PREFIX/share/icons/hicolor/scalable/apps/
		icons.files = org.cubocore.CoreTerminal.svg

		INSTALLS += target icons desktop
}

HEADERS += \
	coreterminal.hpp \
	cserialtermwidget.h \
	ctermwidget.hpp \
	global.hpp \
	ctabwidget.hpp \
	settings.h

SOURCES += \
	coreterminal.cpp \
	cserialtermwidget.cpp \
	ctermwidget.cpp \
	global.cpp \
	main.cpp \
	ctabwidget.cpp \
	settings.cpp

FORMS += \
	CSerialTermWidget.ui
