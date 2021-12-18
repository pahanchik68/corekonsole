/*
    *
    * This file is a part of CoreTerminal.
    * A terminal emulator for C Suite.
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
#include <QDir>
#include <QStandardPaths>
#include <QFontDatabase>

#include <cprime/themefunc.h>
#include <cprime/filefunc.h>
#include <qtermwidget.h>

#include <sys/types.h> // getpwuid()
#include <pwd.h>       // getpwuid()
#include <unistd.h>    // getuid()

#include "settings.h"

settings::settings()
{
	defaultSett = QDir(CPrime::Variables::CC_System_ConfigDir()).filePath("coreapps/coreapps.conf");

	// set some default settings that are user specific
	if (!QFileInfo::exists(defaultSett)) {
		cSetting = new QSettings("coreapps", "coreapps");
		qDebug() << "Settings file " << cSetting->fileName();

		CPrime::FileUtils::setupFolder(CPrime::FolderSetup::ConfigFolder);

		setDefaultSettings();
	} else {
		cSetting = new QSettings(defaultSett, QSettings::NativeFormat);
	}

	// Check whether coreterminal settings exists or not
	if (!cSetting->childGroups().contains("CoreTerminal")) {
		setDefaultSettings();
	}
}

settings::~settings()
{
	delete cSetting;
}

void settings::setDefaultSettings()
{

	cSetting->setValue("CoreApps/KeepActivities", true);
	cSetting->setValue("CoreApps/EnableExperimental", false);
	cSetting->setValue("CoreApps/AutoDetect", true);

	if (autoUIMode() == 2) {
		cSetting->setValue("CoreApps/IconViewIconSize", QSize(56, 56));
		cSetting->setValue("CoreApps/ListViewIconSize", QSize(48, 48));
		cSetting->setValue("CoreApps/ToolsIconSize", QSize(48, 48));
	} else {
		cSetting->setValue("CoreApps/IconViewIconSize", QSize(48, 48));
		cSetting->setValue("CoreApps/ListViewIconSize", QSize(32, 32));
		cSetting->setValue("CoreApps/ToolsIconSize", QSize(24, 24));
	}


	// App specific settings
	// Add system font to CoreTerminal
	QFont monoFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);

	if (not monoFont.family().count()) {
		monoFont = QFont("monospace", 9);
	}

	if (monoFont.styleHint() != QFont::Monospace) {
		monoFont = QFont("monospace", 9);
	}

	cSetting->setValue("CoreTerminal/Font", monoFont);

	QStringList cs = QTermWidget::availableColorSchemes();
	QString colorScheme = "Linux";
	if (cs.contains("WhiteOnBlack", Qt::CaseInsensitive)) {
		colorScheme = "WhiteOnBlack";
	}

	QStringList kt = QTermWidget::availableKeyBindings();
	QString keyTab = "default";
	if (kt.contains("default", Qt::CaseInsensitive)) {
		keyTab = "default";
	}

	struct passwd *pwent;
	pwent = getpwuid(getuid());
	cSetting->setValue("CoreTerminal/Shell", pwent->pw_shell);

	cSetting->setValue("CoreTerminal/Opacity", 100);
	cSetting->setValue("CoreTerminal/HistorySize", 500);
	cSetting->setValue("CoreTerminal/KeyTab", keyTab);
	cSetting->setValue("CoreTerminal/CursorShape", 0);
	cSetting->setValue("CoreTerminal/ColorScheme", colorScheme);
	cSetting->setValue("CoreTerminal/TERM", "xterm-256color");

	cSetting->sync();
}

int settings::autoUIMode() const
{
    if (CPrime::ThemeFunc::getFormFactor() == CPrime::FormFactor::Mobile) {
        return 2; // Mobile
    } else if (CPrime::ThemeFunc::getFormFactor() == CPrime::FormFactor::Tablet &&  CPrime::ThemeFunc::getTouchMode() == true) {
        return 1; // Tablet
    } else {
        return 0; // Desktop
    }
}

settings::cProxy settings::getValue(const QString &appName, const QString &key,
                                    const QVariant &defaultValue)
{
	if (appName == "CoreApps" && key == "UIMode") { // Wants to get CoreApps/UIMode
		// Check whether CoreApps/AutoDetect is On
		bool isAutoDetect = cSetting->value("CoreApps/AutoDetect").toBool();

		if (isAutoDetect)
			return cProxy { cSetting, "Dummy", autoUIMode() };
	}

	return cProxy{ cSetting, appName + "/" + key, defaultValue };
}

QString settings::defaultSettingsFilePath() const
{
	return cSetting->fileName();
}
