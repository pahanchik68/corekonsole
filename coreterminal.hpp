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

#include <QMainWindow>
#include <QFont>
#include <QRect>

#include "settings.h"


class QWidget;
class QCloseEvent;
class CTabWidget;

class CoreTerminal : public QMainWindow {

	Q_OBJECT

public :
	CoreTerminal(QWidget *parent = nullptr);
	~CoreTerminal();

	CTabWidget *TabWidget;

private:
    int             uiMode;
    settings        *smi;
    QSize           listViewIconSize;
    int             terminalOpacity, terminalCursorShape, terminalHistorySize;
    QFont           terminalFont;
    QString         terminalShell, terminalKeyTab, terminalColorScheme;

	void loadSettings();
	void setSettings();
	void createGUI();
	void startTerminal();
	void setupActions();
	void setWindowProperties();

public slots:
	void showHide();

private slots:
	void openFMgr();
	void reloadSettings();

protected:
	void closeEvent(QCloseEvent *cEVent);

};
