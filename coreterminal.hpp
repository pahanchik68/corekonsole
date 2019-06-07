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

#ifndef QTMAIN_HPP
#define QTMAIN_HPP

#include "global.hpp"
#include "ttytabwidget.hpp"


class CoreTerminal : public QMainWindow {

    Q_OBJECT

public :
    CoreTerminal( QWidget *parent = nullptr);
    ~CoreTerminal();

    TtyTabWidget *TabWidget;

private :
    void createGUI();
    void startTerminal();
    void setupActions();
    void setWindowProperties();

public slots :
    void showHide();

private slots:
    void showSettings();
    void openFMgr();

protected :
    void closeEvent( QCloseEvent *cEVent );

};

#endif
