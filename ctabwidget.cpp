/*
	*
    * This file is a part of CoreTerminal.
    * A terminal emulator for CuboCore Application Suite
	* Copyright 2019 Britanicus <marcusbritanicus@gmail.com>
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

#include "ctabwidget.hpp"
#include "ctermwidget.hpp"


CTabWidget::CTabWidget( QWidget *parent ) : QTabWidget( parent ) {

    QSize toolbarIconSize = sm->value("CoreApps", "ToolBarIconSize");

	setMovable( true );
	setTabsClosable( true );
	setDocumentMode( true );

	setObjectName( "tabs" );

	setFocusPolicy( Qt::NoFocus );
    setIconSize(toolbarIconSize);

	connect( this, SIGNAL( tabCloseRequested( int ) ), this, SLOT( closeTab( int ) ) );

	setTabPosition( QTabWidget::North );

	/* New tab button */
	QToolButton *newTabBtn = new QToolButton();
	newTabBtn->setIcon( QIcon::fromTheme( "tab-new" ) );
    newTabBtn->setIconSize(toolbarIconSize);
	newTabBtn->setAutoRaise( true );

	/* Search button */
	QToolButton *searchBtn = new QToolButton();
	searchBtn->setIcon( QIcon::fromTheme( "edit-find" ) );
    searchBtn->setIconSize(toolbarIconSize);
	searchBtn->setAutoRaise( true );

	QHBoxLayout *lyt = new QHBoxLayout();
	lyt->setContentsMargins( QMargins() );
	lyt->setSpacing( 0 );
	lyt->addWidget( newTabBtn );
	lyt->addWidget( searchBtn );

	QWidget *cornerWidget = new QWidget();
	cornerWidget->setLayout( lyt );

	connect( newTabBtn, SIGNAL( clicked() ), this, SLOT( newTerminal() ) );
	connect( searchBtn, SIGNAL( clicked() ), this, SLOT( toggleSearch() ) );

	setCornerWidget( cornerWidget, Qt::TopRightCorner );
}

int CTabWidget::newTerminal() {

	CTermWidget *widget = new CTermWidget( this );
	widget->setFocusPolicy( Qt::StrongFocus );

	int idx = addTab( widget, QIcon::fromTheme( "utilities-terminal" ), "" );
	setTabText( idx, QString( "Terminal %1" ).arg( idx + 1 ) );
	connect( widget, SIGNAL( finished() ), this, SLOT( closeTab() ) );

	setCurrentIndex( idx );

	widget->setFocus();

	return idx;
}

int CTabWidget::newTerminal( QString wDir, QString cmd ) {

	CTermWidget *widget = new CTermWidget( wDir, cmd, this );
	widget->setFocusPolicy( Qt::StrongFocus );

	int idx = addTab( widget, QIcon::fromTheme( "utilities-terminal" ), "" );
	setTabText( idx, QString( "Terminal %1" ).arg( idx + 1 ) );

	connect( widget, SIGNAL( finished() ), this, SLOT( closeTab() ) );

	setCurrentIndex( idx );

	widget->setFocus();

	return idx;
}

int CTabWidget::newTerminalCWD() {

	CTermWidget *curTerm = qobject_cast<CTermWidget *>( currentWidget() );
	QString cwd = curTerm->currentWorkingDirectory();

	return newTerminal( cwd, "" );
}

void CTabWidget::clearTerminal() {

	CTermWidget *widget = qobject_cast<CTermWidget *>( currentWidget() );
	widget->clear();
}

void CTabWidget::copyToClipboard() {

	CTermWidget *widget = qobject_cast<CTermWidget *>( currentWidget() );
	widget->copyClipboard();
}

void CTabWidget::pasteClipboard() {

	CTermWidget *widget = qobject_cast<CTermWidget *>( currentWidget() );
	widget->pasteClipboard();
}

void CTabWidget::closeTab( int tabIndex ) {

	removeTab( tabIndex );

	if ( count() == 0 )
		emit close();

	else {
		for( int idx = 0; idx < count(); idx++ )
			setTabText( idx, QString( "Terminal %1" ).arg( idx + 1 ) );
	}
}

void CTabWidget::prevTerminal() {

	int idx = currentIndex();
	if ( idx == 0 )
		setCurrentIndex( count() - 1 );

	else
		setCurrentIndex( idx - 1 );
}

void CTabWidget::nextTerminal() {

	int idx = currentIndex();
	if ( idx == count() - 1 )
		setCurrentIndex( 0 );

	else
		setCurrentIndex( idx + 1 );
}

void CTabWidget::closeTab() {

	if ( qobject_cast<CTermWidget*>( sender() ) )
		removeTab( indexOf( qobject_cast<CTermWidget*>( sender() ) ) );

	else
		removeTab( currentIndex() );

	if ( count() == 0 ) {
		emit close();
	}

	else {
		for( int idx = 0; idx < count(); idx++ )
			setTabText( idx, QString( "Terminal %1" ).arg( idx + 1 ) );
	}
}

void CTabWidget::toggleSearch() {

	CTermWidget *widget = qobject_cast<CTermWidget *>( currentWidget() );
	widget->toggleShowSearchBar();
}

void CTabWidget::printSelection( bool selection ) {

	CTermWidget *widget = qobject_cast<CTermWidget *>( currentWidget() );
	widget->copyClipboard();

	QClipboard *klipper = qApp->clipboard();
	qDebug() << klipper->text();

	if ( selection ) {
		widget->pasteSelection();
	}
}
