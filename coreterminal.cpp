/*
CoreTerminal is a terminal emulator.

CoreBox is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; version 2
of the License.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, see {http://www.gnu.org/licenses/}. */

#include "coreterminal.h"
#include <QDir>
#include <QMenu>


coreterminal::coreterminal(const QString &workDir, const QString &command, QWidget *parent) : QTermWidget(0, parent)
{
    // Terminal Opacity
    setTerminalOpacity(1.00);
    setWindowOpacity(1.00);

    /* Set the enivronment variable TERM as xterm */
    QProcessEnvironment procEnv = QProcessEnvironment::systemEnvironment();
    procEnv.insert("TERM", "xterm-256color");
    setEnvironment(procEnv.toStringList());

    loadSettings();
    startSetup();
    shotcuts();

    //How many lines going to be in one window.
    setHistorySize(100000);

    if (workDir.count() && QFileInfo(workDir).isDir()) {
        setWorkingDirectory(workDir);
    } else if (workDir.count() && QFileInfo(workDir).isFile()) {
        setWorkingDirectory(QFileInfo(workDir).path());
    } else {
        setWorkingDirectory(currentWorkingDirectory());
    }


    QStringList shArgs = QStringList() << "-il" << "-c" << command;			//.split( QRegExp( "\\s+" ), QString::SkipEmptyParts );

    setShellProgram("/bin/bash");
    if (!command.isEmpty())
        setArgs(shArgs);

    setMotionAfterPasting(2);
    setFlowControlEnabled(true);
    setFlowControlWarningEnabled(true);

    startShellProgram();

    this->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, &coreterminal::customContextMenuRequested, this, &coreterminal::contextMenuRequested);
    // Context menu
    menu = new QMenu;
    QAction *copyAct = new QAction(/* Set icon */"Copy");
    QAction *pasteAct = new QAction(/* Set icon */"Paste");
    QAction *cutAct = new QAction(/* Set icon */"Cut");

    menu->addAction(copyAct);
    menu->addAction(pasteAct);
    menu->addAction(cutAct);

    connect(copyAct, &QAction::triggered, [this]() {
        this->copyClipboard();
    });

    connect(pasteAct, &QAction::triggered, [this]() {
        this->pasteClipboard();
    });

    connect(cutAct, &QAction::triggered, [this]() {
        this->copyClipboard();
    });
    //=============

    connect(this, &coreterminal::titleChanged, [=]() {
        QString path = QFileInfo(currentWorkingDirectory()).isRoot() ? "/" : QFileInfo(currentWorkingDirectory()).baseName();
        setWindowTitle(path + " - CoreTerminal");
    });
    connect(this, &coreterminal::finished, this, &coreterminal::close);


    setFocusPolicy(Qt::StrongFocus);
    setFocus();
}

/**
 * @brief Setup ui elements
 */
void coreterminal::startSetup()
{
    // set window size
    if(touch)this->setWindowState(Qt::WindowMaximized);
    else this->resize(800,500);

    // Available Color Schemes
    /*  BlackOnLightYellow.schema
        BlackOnRandomLight.colorscheme
        BlackOnWhite.schema
        DarkPastels.colorscheme
        GreenOnBlack.colorscheme
        Linux.colorscheme
        Transparent.colorscheme
        WhiteOnBlack.schema
     */
    if (sm.getStyleMode()) {
        setColorScheme("BlackOnWhite");
    } else {
        setColorScheme("DarkPastels");
    }

    setKeyBindings("linux");
    setScrollBarPosition(QTermWidget::ScrollBarRight);
}

/**
 * @brief Loads application settings
 */
void coreterminal::loadSettings()
{
    //touch mode
    touch = sm.getTouchMode();
}

void coreterminal::shotcuts()
{
    QShortcut *shortcut;

    shortcut = new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_C), this);
    connect(shortcut, &QShortcut::activated, this, &coreterminal::copyClipboard);
    shortcut = new QShortcut(QKeySequence(Qt::CTRL + Qt::Key_V), this);
    connect(shortcut, &QShortcut::activated, this, &coreterminal::pasteClipboard);

}

QString coreterminal::currentWorkingDirectory()
{
    QString cwd = QString("/proc/%1/cwd").arg(getShellPID());
    return QFileInfo(cwd).symLinkTarget();
}

void coreterminal::handleFSWSignals(QString)
{
    if (QFileInfo(QString("/proc/%1/cwd").arg(getShellPID())).symLinkTarget() == oldCWD)
        return;

    oldCWD = QFileInfo(QString("/proc/%1/cwd").arg(getShellPID())).symLinkTarget();
    emit chDir(oldCWD);
}

void coreterminal::contextMenuRequested(const QPoint &pos)
{
    qDebug() << pos;
    menu->exec(this->mapToGlobal(pos));
}

void coreterminal::closeEvent(QCloseEvent *cEvent)
{
    cEvent->ignore();
    sendText(QString::fromLocal8Bit("exit\n"));
    emit finished();
    cEvent->accept();
}
