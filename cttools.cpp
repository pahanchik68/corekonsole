/*
	*
    * This file is a part of CoreTerminal.
    * A terminal emulator for CuboCore Application Suite
	* Copyright 2019 Britanicus <marcusbritanicus@gmail.com>
	*

	*
	* This program is free software; you can redistribute it and/or modify
	* it under the terms of the GNU General Public License as published by
	* the Free Software Foundation; either version 2 of the License, or
	* (at your option) any later version.
	*

	*
	* This program is distributed in the hope that it will be useful,
	* but WITHOUT ANY WARRANTY; without even the implied warranty of
	* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	* GNU General Public License for more details.
	*

	*
	* You should have received a copy of the GNU General Public License
	* along with this program; if not, write to the Free Software
	* Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston,
	* MA 02110-1301, USA.
	*
*/

#include "cttools.hpp"

#include <gnu/libc-version.h>
#include <sys/utsname.h>
#include <getopt.h>
#include <unistd.h>
#include <sys/stat.h>


QString getStyleSheet( QString Widget ) {

	QFile file( qApp->tr( ":/StyleSheets/%1.qss" ).arg( Widget ) );
	if ( !file.open( QIODevice::ReadOnly | QIODevice::Text ) )
		return QString();

	QString QSS = QString( file.readAll() );
	file.close();

	return QSS;
}

const char* platform() {

	struct utsname buffer;
	uname( &buffer );

	QString Qt4Version = QString( "Powered by Qt " ) + QT_VERSION_STR + " on Linux " + buffer.release;
	QString GCCVersion = QString( "Compiled with GCC " ) + __VERSION__;

	QString version = Qt4Version + '\n' + GCCVersion;

	return qPrintable( version );
}

bool exists( QString path ) {

	return not access( path.toLocal8Bit().constData(), F_OK );
}

bool isExecutable( QString path ) {

	struct stat statbuf;
	if ( stat( path.toLocal8Bit().data(), &statbuf ) != 0 )
		return false;

	if ( statbuf.st_mode & S_IXUSR )
		return true;

	return false;
};
