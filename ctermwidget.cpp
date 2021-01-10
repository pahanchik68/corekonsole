/*
	*
	* This file is a part of CoreTerminal.
	* A terminal emulator for CuboCore Application Suite
	* Copyright 2019 CuboCore Group
	*

	*
	* This program is free software; you can redistribute it and/or modify
	* it under the terms of the GNU General Public License as published by
	* the Free Software Foundation; either version 3 of the License, or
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

#include <QFileInfo>
#include <QMenu>
#include <QProcessEnvironment>

#include "global.hpp"
#include "ctermwidget.hpp"


CTermWidget::CTermWidget( QWidget *parent )
	: QTermWidget( 0, parent )
	, smi(new settings)
{
	basicInit();

	startShellProgram();
	globalObj::watcher()->addPath( QString( "/proc/%1/" ).arg( getShellPID() ) );
	oldCWD = QFileInfo( QString( "/proc/%1/cwd" ).arg( getShellPID() ) ).symLinkTarget();
	connect( globalObj::watcher(), SIGNAL( directoryChanged( const QString& ) ), this, SLOT( handleFSWSignals( QString ) ) );

	setFocus();
}

CTermWidget::CTermWidget( QString wDir, QWidget *parent )
	: QTermWidget( 0, parent )
	, smi(new settings)
{
	basicInit();

	setWorkingDirectory( wDir );

	startShellProgram();
	globalObj::watcher()->addPath( QString( "/proc/%1/" ).arg( getShellPID() ) );
	oldCWD = QFileInfo( QString( "/proc/%1/cwd" ).arg( getShellPID() ) ).symLinkTarget();
	connect( globalObj::watcher(), SIGNAL( directoryChanged( const QString& ) ), this, SLOT( handleFSWSignals( QString ) ) );

	setFocus();
}

CTermWidget::CTermWidget( QString wDir, QString cmd, QWidget *parent )
	: QTermWidget( 0, parent )
	, smi(new settings)
{
	basicInit();

	setWorkingDirectory( wDir );

	if ( not cmd.isEmpty() )
		setArgs( QStringList() << "-l" << "-c" << cmd );

	startShellProgram();

	setFocus();
}

void CTermWidget::basicInit()
{
	loadSettings();

	/* Set the enivronment variable TERM as xterm */
	QProcessEnvironment procEnv = QProcessEnvironment::systemEnvironment();
	procEnv.insert( "TERM", "xterm-256color" );
	setEnvironment( procEnv.toStringList() );

	setColorScheme(terminalColorScheme);
	setKeyBindings(terminalKeyTab);

	setScrollBarPosition( QTermWidget::ScrollBarRight );

	setTerminalFont(terminalFont);
	setHistorySize(terminalHistorySize);
	#ifndef OLD_QTERMWIDGET
        setKeyboardCursorShape( ( QTermWidget::KeyboardCursorShape )( int )smi->getValue( "CoreTerminal", "CursorShape" ) );
	#endif

	setShellProgram(terminalShell);

	setMotionAfterPasting( 2 );
	setFlowControlEnabled( true );
	setFlowControlWarningEnabled( true );

	setTerminalOpacity( 1.0 * terminalOpacity / 100 );

	/* Actions */
	copyAct = new QAction( QIcon::fromTheme( "edit-copy" ), "Copy", this );
	connect( copyAct, SIGNAL( triggered() ), this, SLOT( copyClipboard() ) );

	pasteSelAct = new QAction( QIcon::fromTheme( "edit-paste" ), "Paste Selection", this );
	connect( pasteSelAct, SIGNAL( triggered() ), this, SLOT( pasteSelection() ) );

	pasteClipAct = new QAction( QIcon::fromTheme( "edit-paste" ), "Paste Clipboard", this );
	connect( pasteClipAct, SIGNAL( triggered() ), this, SLOT( pasteClipboard() ) );

	clearAct = new QAction( QIcon::fromTheme( "edit-clear" ), "Clear Terminal", this );
	connect( clearAct, SIGNAL( triggered() ), this, SLOT( clear() ) );

	searchAct = new QAction( QIcon::fromTheme( "edit-find" ), "Search Terminal", this );
	connect( searchAct, SIGNAL( triggered() ), this, SLOT( toggleShowSearchBar() ) );

	setContextMenuPolicy( Qt::CustomContextMenu );
	connect( this, SIGNAL( customContextMenuRequested( const QPoint & ) ), this, SLOT( showCustomContextMenu( const QPoint & ) ) );
}

QString CTermWidget::currentWorkingDirectory()
{
	QString cwd = QString( "/proc/%1/cwd" ).arg( getShellPID() );
	return QFileInfo( cwd ).symLinkTarget();
}

void CTermWidget::loadSettings()
{
    terminalFont = smi->getValue("CoreTerminal", "Font");
    terminalOpacity = smi->getValue("CoreTerminal", "Opacity");
    terminalHistorySize = smi->getValue("CoreTerminal", "HistorySize");
    terminalKeyTab = static_cast<QString>(smi->getValue("CoreTerminal", "KeyTab"));
    terminalShell = static_cast<QString>(smi->getValue("CoreTerminal", "Shell"));
    terminalColorScheme = static_cast<QString>(smi->getValue("CoreTerminal", "ColorScheme"));
}

void CTermWidget::handleFSWSignals( QString )
{
	if ( QFileInfo( QString( "/proc/%1/cwd" ).arg( getShellPID() ) ).symLinkTarget() == oldCWD )
		return;

	oldCWD = QFileInfo( QString( "/proc/%1/cwd" ).arg( getShellPID() ) ).symLinkTarget();
	emit chDir( oldCWD );
}

void CTermWidget::showCustomContextMenu( const QPoint &pos )
{
	QMenu *menu = new QMenu( this );

	menu->addAction( copyAct );
	menu->addAction( pasteSelAct );
	menu->addAction( pasteClipAct );
	menu->addSeparator();
	menu->addAction( clearAct );
	menu->addSeparator();
	menu->addAction( searchAct );
	menu->exec( mapToGlobal( pos ) );
}
