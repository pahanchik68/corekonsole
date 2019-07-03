#-------------------------------------------------
#
# Project created by QtCreator 2018-08-20T09:12:54
#
#-------------------------------------------------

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

# Build section
BUILD_PREFIX = $$(CA_BUILD_DIR)

isEmpty( BUILD_PREFIX ) {
	BUILD_PREFIX = ./build
}

# finds package version by invoking 'pkg-config'
# $$1 = package
defineReplace(findPackage) {
    # using <package>Version variable
    pkg = $${1}Version
    !defined($$pkg, var) {
        # cache miss
        # note: $$pkgConfigExecutable() is an undocumented function from qt_functions.prf
        $$pkg = $$system($$pkgConfigExecutable() --modversion $$1)
        # cannot store the empty value
        isEmpty($$pkg): $$pkg = 0
        # save to the stash file
        cache($$pkg, stash)
    }
    # return value of <package>Version
    return($$eval($$pkg))
}

qtw5 = $$findPackage(qtermwidget5)
equals(qtw5, 0) {
    error( "Please install the QTermWidget package." )
}
else:!versionAtLeast(qtw5, 0.8.0) {
    warning( "Found an old version of QTermWidget5 ($$qtw5)." )
    warning( "Some functionality will be missing." )
    DEFINES += OLD_QTERMWIDGET
} else {
    # nothing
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

RESOURCES += \
    icons.qrc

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
