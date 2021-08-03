project( coreterminal )
cmake_minimum_required( VERSION 3.8 )

set( PROJECT_VERSION 4.3.0 )
set( PROJECT_VERSION_MAJOR 4 )
set( PROJECT_VERSION_MINOR 3 )
set( PROJECT_VERSION_PATCH 0 )

set( PROJECT_VERSION_MAJOR_MINOR ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR} )
add_compile_definitions(VERSION_TEXT="${PROJECT_VERSION}")

set( CMAKE_CXX_STANDARD 17 )
set( CMAKE_INCLUDE_CURRENT_DIR ON )
set( CMAKE_AUTOMOC ON )
#set( CMAKE_BUILD_TYPE Release )

add_definitions ( -Wall )
if ( CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT )
    set( CMAKE_INSTALL_PREFIX "/usr" CACHE PATH "Location for installing the project" FORCE )
endif()

add_compile_definitions(PREFIX_PATH="${CMAKE_INSTALL_PREFIX}")

find_package ( Qt5Widgets REQUIRED )
find_package ( Qt5Core REQUIRED )
find_package ( Qt5Gui REQUIRED )
find_package ( Qt5SerialPort REQUIRED )

find_package ( qtermwidget5 REQUIRED )
if ( qtermwidget5_VERSION VERSION_LESS_EQUAL 0.8.0 )
	message( WARNING "Found an old version of QTermWidget5 ${qtermwidget5_VERSION}. Some functionality will be missing." )
	add_compile_definitions(OLD_QTERMWIDGET)
else()
	message( "Using QTermWidget5, version ${qtermwidget5_VERSION}." )
endif()

set ( coreterminal_HDRS
	global.hpp
	settings.h
)

set ( coreterminal_SRCS
	coreterminal.cpp
	cserialtermwidget.cpp
	ctermwidget.cpp
	global.cpp
	main.cpp
	ctabwidget.cpp
	settings.cpp
)

set ( coreterminal_UIS
	CSerialTermWidget.ui
)
QT5_WRAP_UI(UIS ${coreterminal_UIS})

set ( coreterminal_MOCS
	coreterminal.hpp
	cserialtermwidget.h
	ctermwidget.hpp
	ctabwidget.hpp
)
QT5_WRAP_CPP(MOCS ${coreterminal_MOCS})

add_executable ( coreterminal ${coreterminal_SRCS} ${UIS} ${MOCS} )
target_link_libraries ( coreterminal  Qt5::Core Qt5::Gui Qt5::Widgets Qt5::SerialPort qtermwidget5 cprime-widgets cprime-core )

# Installation: Main Executable
install( TARGETS coreterminal DESTINATION bin )
install( FILES org.cubocore.CoreTerminal.desktop DESTINATION share/applications )
install( FILES org.cubocore.CoreTerminal.svg DESTINATION share/icons/hicolor/scalable/apps/ )
