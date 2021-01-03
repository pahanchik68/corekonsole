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

#pragma once

#include "settings.h"

#include <qtermwidget5/qtermwidget.h>

class CTermWidget : public QTermWidget {

    Q_OBJECT

public :
    CTermWidget( QWidget *parent = nullptr );
    CTermWidget( QString, QWidget *parent = nullptr );
    CTermWidget( QString, QString, QWidget *parent = nullptr );
    QString currentWorkingDirectory();

private:
    int terminalOpacity;
    int terminalHistorySize;
    QFont terminalFont;
    QString terminalShell;
    QString terminalKeyTab;
    QString terminalColorScheme;
    settings        *smi;

    void loadSettings();

    QString oldCWD;
    void basicInit();
    QAction *copyAct, *pasteSelAct, *pasteClipAct, *clearAct, *searchAct;

private slots:
    void handleFSWSignals( QString );
    void showCustomContextMenu( const QPoint & );

Q_SIGNALS:
    void chDir( QString );
};
