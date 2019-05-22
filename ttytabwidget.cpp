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

#include "ttytabwidget.hpp"
#include "ctermwidget.hpp"

TtyTabWidget::TtyTabWidget( QWidget *parent, bool mode ) : QTabWidget( parent ) {

	/* DropDownMode */
	ddMode = mode;

	setMovable( true );
	setTabsClosable( true );
	setDocumentMode( true );

	setFocusPolicy( Qt::NoFocus );

	connect( this, SIGNAL( tabCloseRequested( int ) ), this, SLOT( closeTab( int ) ) );

	setTabPosition( QTabWidget::North );

	/* New tab button */
	QToolButton *newTabBtn = new QToolButton();
	newTabBtn->setIcon( QIcon::fromTheme( "tab-new" ) );
	newTabBtn->setAutoRaise( true );

	connect( newTabBtn, SIGNAL( clicked() ), this, SLOT( newTerminal() ) );
	setCornerWidget( newTabBtn, Qt::TopRightCorner );
};

int TtyTabWidget::newTerminal() {

	CTermWidget *widget = new CTermWidget( this );
	widget->setFocusPolicy( Qt::StrongFocus );

	int idx = addTab( widget, QIcon::fromTheme( "utilities-terminal" ), "" );
	setTabText( idx, QString( "Terminal %1" ).arg( idx + 1 ) );
	connect( widget, SIGNAL( finished() ), this, SLOT( closeTab() ) );

	setCurrentIndex( idx );

	widget->setFocus();

	return idx;
};

int TtyTabWidget::newTerminal( QString wDir, QString cmd ) {

	CTermWidget *widget = new CTermWidget( wDir, cmd, this );
	widget->setFocusPolicy( Qt::StrongFocus );

	int idx = addTab( widget, QIcon::fromTheme( "utilities-terminal" ), "" );
	setTabText( idx, QString( "Terminal %1" ).arg( idx + 1 ) );

	connect( widget, SIGNAL( finished() ), this, SLOT( closeTab() ) );

	setCurrentIndex( idx );

	widget->setFocus();

	return idx;
};

int TtyTabWidget::newTerminalCWD() {

	CTermWidget *curTerm = qobject_cast<CTermWidget *>( currentWidget() );
	QString cwd = curTerm->currentWorkingDirectory();

	return newTerminal( cwd, "" );
};

void TtyTabWidget::clearTerminal() {

	CTermWidget *widget = qobject_cast<CTermWidget *>( currentWidget() );
	widget->clear();
};

void TtyTabWidget::copyToClipboard() {

	CTermWidget *widget = qobject_cast<CTermWidget *>( currentWidget() );
	widget->copyClipboard();
};

void TtyTabWidget::pasteClipboard() {

	CTermWidget *widget = qobject_cast<CTermWidget *>( currentWidget() );
	widget->pasteClipboard();
};

void TtyTabWidget::closeTab( int tabIndex ) {

	removeTab( tabIndex );

	if ( count() == 0 ) {
		if ( ddMode )
			newTerminal();

		else
			emit close();
	}

	else {
		for( int idx = 0; idx < count(); idx++ )
			setTabText( idx, QString( "Terminal %1" ).arg( idx + 1 ) );
	}
};

void TtyTabWidget::prevTerminal() {

	int idx = currentIndex();
	if ( idx == 0 )
		setCurrentIndex( count() - 1 );

	else
		setCurrentIndex( idx - 1 );
};

void TtyTabWidget::nextTerminal() {

	int idx = currentIndex();
	if ( idx == count() - 1 )
		setCurrentIndex( 0 );

	else
		setCurrentIndex( idx + 1 );
};

void TtyTabWidget::closeTab() {

	if ( qobject_cast<CTermWidget*>( sender() ) )
		removeTab( indexOf( qobject_cast<CTermWidget*>( sender() ) ) );

	else
		removeTab( currentIndex() );

	if ( count() == 0 ) {
		if ( ddMode )
			newTerminal();

		else
			emit close();
	}

	else {
		for( int idx = 0; idx < count(); idx++ )
			setTabText( idx, QString( "Terminal %1" ).arg( idx + 1 ) );
	}
};

void TtyTabWidget::printSelection( bool selection ) {

	CTermWidget *widget = qobject_cast<CTermWidget *>( currentWidget() );
	widget->copyClipboard();

	QClipboard *klipper = qApp->clipboard();
	qDebug() << klipper->text();

	if ( selection ) {
		widget->pasteSelection();
	}
};
