TARGET   = coreterminal
TEMPLATE = app

QT      += core gui widgets

VERSION  = 3.0.0

# Library section
unix:!macx: LIBS += -lcprime
unix:!macx: LIBS += -lqtermwidget5

# Disable warnings, enable threading support and c++11
CONFIG  += thread silent build_all link_pkgconfig

# Disable QDebug on Release build
CONFIG(release, debug|release):DEFINES += QT_NO_DEBUG_OUTPUT

# C++11
QMAKE_CXXFLAGS += -std=c++11

# Definetion section
DEFINES += QT_DEPRECATED_WARNINGS
DEFINES += "HAVE_POSIX_OPENPT"

# Build section
BUILD_PREFIX = $$(CA_BUILD_DIR)

isEmpty( BUILD_PREFIX ) {
	BUILD_PREFIX = ./build
}

qtermver = $$system($$pkgConfigExecutable() --modversion qtermwidget5)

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


unix {
        isEmpty(PREFIX) {
                PREFIX = /usr
        }
        BINDIR = $$PREFIX/bin

        target.path = $$BINDIR

        desktop.path = $$PREFIX/share/applications/
        desktop.files = "*.desktop"

        icons.path = /usr/share/icons/hicolor/scalable/apps/
        icons.files = coreterminal.svg

        INSTALLS += target icons desktop
}

HEADERS += \
    coreterminal.hpp \
    ctermwidget.hpp \
    global.hpp \
    ctabwidget.hpp

SOURCES += \
    coreterminal.cpp \
    ctermwidget.cpp \
    main.cpp \
    ctabwidget.cpp
