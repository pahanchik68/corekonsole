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

#include "ctsettingsdialog.hpp"
#include <qtermwidget5/qtermwidget.h>

CTSettingsDialog::CTSettingsDialog() : QDialog() {

	createGUI();
};

void CTSettingsDialog::createGUI() {

	QLabel *shellLabel = new QLabel( "She&ll program" );
	QLabel *comboLabel = new QLabel( "Color &Scheme" );
	QLabel *dspinLabel = new QLabel( "Tr&ansparency" );
	QLabel *fontLabel = new QLabel( "&Font" );

	shellEdit = new QLineEdit( this );
	shellEdit->setText( settings.value( "Shell", "/bin/bash" ).toString() );
	shellLabel->setBuddy( shellEdit );
	connect( shellEdit, SIGNAL( textEdited( QString ) ), this, SLOT( saveShell( QString ) ) );

	colorSchemesCombo = new QComboBox();
	colorSchemesCombo->addItems( QTermWidget::availableColorSchemes() );
	colorSchemesCombo->setCurrentIndex( QTermWidget::availableColorSchemes().indexOf( settings.value( "ColorScheme" ).toString() ) );
	connect( colorSchemesCombo, SIGNAL( currentIndexChanged( int ) ), this, SLOT( setColorScheme() ) );

	transparencySpin = new QDoubleSpinBox();
	transparencySpin->setRange( 0.00, 1.00 );
	transparencySpin->setSingleStep( 0.01 );
	transparencySpin->setValue( 1 - settings.value( "Opacity" ).toReal() );
	connect( transparencySpin, SIGNAL( valueChanged( double ) ), this, SLOT( setTransparency() ) );

	fontCombo = new QFontComboBox();
	QFont font = settings.value( "Font" ).value<QFont>();
	fontCombo->setCurrentFont( font );
	fontCombo->setFontFilters( QFontComboBox::MonospacedFonts );
	connect( fontCombo, SIGNAL( currentFontChanged( const QFont& ) ), this, SLOT( setFont( QFont ) ) );

	fontSizeSpin = new QSpinBox();
	fontSizeSpin->setRange( 0, 72 );
	fontSizeSpin->setSingleStep( 1 );
	fontSizeSpin->setValue( settings.value( "Font" ).value<QFont>().pointSize() );
	connect( fontSizeSpin, SIGNAL( valueChanged( int ) ), this, SLOT( setFont( int ) ) );

	enableTransparencyCheck = new QCheckBox( "Enable &Transparency" );
	enableTransparencyCheck->setChecked( settings.value( "EnableTransparency" ).toBool() );
	connect( enableTransparencyCheck, SIGNAL( toggled( bool ) ), this, SLOT( setEnableTransparency() ) );

	borderlessCheck = new QCheckBox( "&Hide Window Borders (Requires restart)" );
	borderlessCheck->setChecked( settings.value( "Borderless" ).toBool() );
	borderlessCheck->setToolTip( "Requires restart of all running terminal windows" );
	connect( borderlessCheck, SIGNAL( toggled( bool ) ), this, SLOT( setBorderless() ) );

	comboLabel->setBuddy( colorSchemesCombo );
	dspinLabel->setBuddy( transparencySpin );
	fontLabel->setBuddy( fontCombo );

	QPushButton *okBtn = new QPushButton( QIcon::fromTheme( "dialog-close" ), tr( "&Close" ) );
	connect( okBtn, SIGNAL( clicked() ), this, SLOT( close() ) );

	QGridLayout *lyt = new QGridLayout();

	lyt->addWidget( shellLabel, 0, 0 );
	lyt->addWidget( shellEdit, 0, 1 );

	lyt->addWidget( comboLabel, 1, 0 );
	lyt->addWidget( colorSchemesCombo, 2, 0 );

	lyt->addWidget( dspinLabel, 1, 1 );
	lyt->addWidget( transparencySpin, 2, 1 );

	QHBoxLayout *fLyt = new QHBoxLayout();
	fLyt->addWidget( fontLabel );
	fLyt->addStretch();
	fLyt->addWidget( fontCombo );
	fLyt->addWidget( fontSizeSpin );
	lyt->addLayout( fLyt, 3, 0, 1, 2 );

	lyt->addWidget( enableTransparencyCheck, 4, 0, Qt::AlignLeft );
	lyt->addWidget( borderlessCheck, 5, 0, Qt::AlignLeft );

	lyt->addWidget( okBtn, 6, 1, Qt::AlignRight );

	setLayout( lyt );

	setWindowTitle( "CoreTerminal - Settings" );
	setWindowIcon( QIcon( ":/icons/qterminal.png" ) );
};

void CTSettingsDialog::saveShell( QString sh ) {

	if ( exists( sh ) and isExecutable( sh ) ) {
		settings.setValue( "Shell", sh );
		settings.sync();
	}
};

void CTSettingsDialog::setColorScheme() {

	QString colorScheme = colorSchemesCombo->currentText();
	settings.setValue( "ColorScheme", colorScheme );
	settings.sync();
};

void CTSettingsDialog::setFont( QFont font ) {

	font.setPointSize( fontSizeSpin->value() );

	settings.setValue( "Font", font );
	settings.sync();
};

void CTSettingsDialog::setFont( int size ) {

	QFont font( fontCombo->currentFont() );
	font.setPointSize( size );

	settings.setValue( "Font", font );
	settings.sync();
};

void CTSettingsDialog::setEnableTransparency() {

	settings.setValue( "EnableTransparency", enableTransparencyCheck->isChecked() );
	settings.sync();
};

void CTSettingsDialog::setTransparency() {

	qreal opacity = 1 - transparencySpin->value();
	settings.setValue( "Opacity", opacity );
	settings.sync();
};

void CTSettingsDialog::setBorderless() {

	settings.setValue( "Borderless", borderlessCheck->isChecked() );
	settings.sync();
};
