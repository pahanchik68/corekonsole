/*
  *
  * This file is a part of CoreTerminal. A terminal emulator for C Suite. Copyright 2019 CuboCore Group
  *
  *
  *
  * This program is free software; you can redistribute it and/or modify it under the terms of the GNU General
  * Public License as published by the Free Software Foundation; either version 3 of the License, or (at your
  * option) any later version.
  *
  *
  *
  * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the
  * implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public
  * License for more details.
  *
  *
  *
  * You should have received a copy of the GNU General Public License along with this program; if not, write to
  * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
  *
  */

#pragma once

#include <QFont>
#include <QMainWindow>
#include <QRect>

class QWidget;
class QCloseEvent;
class CTabWidget;
class QFontMetrics;
class settings;

class CoreTerminal : public QMainWindow
{
    Q_OBJECT

public:
    CoreTerminal(settings *s, QWidget *parent = nullptr);
    ~CoreTerminal();

private:
    int uiMode, mRows, mCols;
    QSize windowSize;
    settings *smi;
    bool windowMaximized;
    CTabWidget *TabWidget{};
    QFontMetrics *fm{};

    void loadSettings();
    void createGUI();
    void startTerminal();
    void setupActions();
    void setWindowProperties();

    int getHeightByRow(int row);
    int getWidthByColumn(int column);
    int getRowsCount();
    int getColumnsCount();

public slots:
    void showHide();

private slots:
    void openFMgr();
    void reloadSettings();

protected:
    void closeEvent(QCloseEvent *cEVent) override;
};
