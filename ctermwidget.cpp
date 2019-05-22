/*
	*
	* This file is a part of CoreFM.
	* CoreFM is a file manager for CuboCore Application Suite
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

#include "ctermwidget.hpp"

CTermWidget::CTermWidget( QWidget *parent ) : QTermWidget( 0, parent ) {

	if ( settings.value( "EnableTransparency" ).toBool() )
		setTerminalOpacity( settings.value( "Opacity" ).toReal() );

	/* Set the enivronment variable TERM as xterm */
	QProcessEnvironment procEnv = QProcessEnvironment::systemEnvironment();
	procEnv.insert( "TERM", "xterm-256color" );
	setEnvironment( procEnv.toStringList() );

	if ( not watcher->files().contains( settings.fileName() ) )
		watcher->addPath( settings.fileName() );

	connect( watcher, SIGNAL( fileChanged( QString ) ), this, SLOT( reloadSettings() ) );

	setColorScheme( settings.value( "ColorScheme" ).toString() );
	setScrollBarPosition( QTermWidget::ScrollBarRight );
	setStyleSheet( getStyleSheet( "QTermWidget" ) );

	setTerminalFont( settings.value( "Font" ).value<QFont>() );
	setHistorySize( 10000 );										// Infinte scroll back

	setShellProgram( settings.value( "Shell" ).toString() );

	setMotionAfterPasting( 2 );
	setFlowControlEnabled( true );
	setFlowControlWarningEnabled( true );

	startShellProgram();
	watcher->addPath( QString( "/proc/%1/" ).arg( getShellPID() ) );
	oldCWD = QFileInfo( QString( "/proc/%1/cwd" ).arg( getShellPID() ) ).symLinkTarget();
	connect( watcher, SIGNAL( directoryChanged( const QString& ) ), this, SLOT( handleFSWSignals( QString ) ) );

	setFocus();
};

CTermWidget::CTermWidget( QString wDir, QWidget *parent ) : QTermWidget( 0, parent ) {

	if ( settings.value( "EnableTransparency" ).toBool() )
		setTerminalOpacity( settings.value( "Opacity" ).toReal() );

	/* Set the enivronment variable TERM as xterm */
	QProcessEnvironment procEnv = QProcessEnvironment::systemEnvironment();
	procEnv.insert( "TERM", "xterm-256color" );
	setEnvironment( procEnv.toStringList() );

	if ( not watcher->files().contains( settings.fileName() ) )
		watcher->addPath( settings.fileName() );

	connect( watcher, SIGNAL( fileChanged( QString ) ), this, SLOT( reloadSettings() ) );

	setColorScheme( settings.value( "ColorScheme" ).toString() );
	setScrollBarPosition( QTermWidget::ScrollBarRight );
	setStyleSheet( getStyleSheet( "QTermWidget" ) );

	setTerminalFont( settings.value( "Font" ).value<QFont>() );
	setHistorySize( 10000 );										// Infinte scroll back

	setWorkingDirectory( wDir );
	setShellProgram( settings.value( "Shell" ).toString() );

	setMotionAfterPasting( 2 );
	setFlowControlEnabled( true );
	setFlowControlWarningEnabled( true );

	startShellProgram();

	setFocus();
};

CTermWidget::CTermWidget( QString wDir, QString cmd, QWidget *parent ) : QTermWidget( 0, parent ) {

	if ( settings.value( "EnableTransparency" ).toBool() )
		setTerminalOpacity( settings.value( "Opacity" ).toReal() );

	/* Set the enivronment variable TERM as xterm */
	QProcessEnvironment procEnv = QProcessEnvironment::systemEnvironment();
	procEnv.insert( "TERM", "xterm-256color" );
	setEnvironment( procEnv.toStringList() );

	if ( not watcher->files().contains( settings.fileName() ) )
		watcher->addPath( settings.fileName() );

	connect( watcher, SIGNAL( fileChanged( QString ) ), this, SLOT( reloadSettings() ) );

	setColorScheme( settings.value( "ColorScheme" ).toString() );
	setScrollBarPosition( QTermWidget::ScrollBarRight );
	setStyleSheet( getStyleSheet( "QTermWidget" ) );

	setTerminalFont( settings.value( "Font" ).value<QFont>() );
	setHistorySize( 10000 );

	setWorkingDirectory( wDir );
	// Do not use interactive mode.
	QStringList shArgs = QStringList() << "-l" << "-c" << cmd;

	setShellProgram( settings.value( "Shell" ).toString() );
	if ( not cmd.isEmpty() )
		setArgs( shArgs );

	setMotionAfterPasting( 2 );
	setFlowControlEnabled( true );
	setFlowControlWarningEnabled( true );

	startShellProgram();

	setFocus();
};

QString CTermWidget::currentWorkingDirectory() {

	QString cwd = QString( "/proc/%1/cwd" ).arg( getShellPID() );
	return QFileInfo( cwd ).symLinkTarget();
};

void CTermWidget::reloadSettings() {

	if ( settings.value( "EnableTransparency" ).toBool() )
		setTerminalOpacity( settings.value( "Opacity" ).toReal() );

	else
		setTerminalOpacity( 1 );

	setColorScheme( settings.value( "ColorScheme" ).toString() );
	setTerminalFont( settings.value( "Font" ).value<QFont>() );
};

void CTermWidget::handleFSWSignals( QString ) {

	if ( QFileInfo( QString( "/proc/%1/cwd" ).arg( getShellPID() ) ).symLinkTarget() == oldCWD )
		return;

	oldCWD = QFileInfo( QString( "/proc/%1/cwd" ).arg( getShellPID() ) ).symLinkTarget();
	emit chDir( oldCWD );
};
