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

#include "ctsettingsdialog.hpp"

#include <qtermwidget5/qtermwidget.h>


CTSettingsDialog::CTSettingsDialog() : QDialog() {

	createGUI();
};

void CTSettingsDialog::createGUI() {

	QLabel *shellLabel = new QLabel( "She&ll program" );
	QLabel *comboLabel = new QLabel( "Color &Scheme" );
	QLabel *fontLabel = new QLabel( "&Font" );

	shellEdit = new QLineEdit( this );
	shellEdit->setText( settings.value( "Shell", "/bin/bash" ).toString() );
	shellLabel->setBuddy( shellEdit );
	connect( shellEdit, SIGNAL( textEdited( QString ) ), this, SLOT( saveShell( QString ) ) );

	colorSchemesCombo = new QComboBox();
	colorSchemesCombo->addItems( QTermWidget::availableColorSchemes() );
	colorSchemesCombo->setCurrentIndex( QTermWidget::availableColorSchemes().indexOf( settings.value( "ColorScheme" ).toString() ) );
	connect( colorSchemesCombo, SIGNAL( currentIndexChanged( int ) ), this, SLOT( setColorScheme() ) );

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

	comboLabel->setBuddy( colorSchemesCombo );
	fontLabel->setBuddy( fontCombo );

	QPushButton *okBtn = new QPushButton( QIcon::fromTheme( "dialog-close" ), tr( "&Close" ) );
	connect( okBtn, SIGNAL( clicked() ), this, SLOT( close() ) );

	QGridLayout *lyt = new QGridLayout();

	lyt->addWidget( shellLabel, 0, 0 );
	lyt->addWidget( shellEdit, 0, 1 );

	lyt->addWidget( comboLabel, 1, 0 );
	lyt->addWidget( colorSchemesCombo, 1, 1 );

	QHBoxLayout *fLyt = new QHBoxLayout();
	fLyt->addWidget( fontLabel );
	fLyt->addStretch();
	fLyt->addWidget( fontCombo );
	fLyt->addWidget( fontSizeSpin );
	lyt->addLayout( fLyt, 2, 0, 1, 2 );

	lyt->addWidget( okBtn, 6, 1, Qt::AlignRight );

	setLayout( lyt );

	setWindowTitle( "CoreTerminal - Settings" );
	setWindowIcon( QIcon( ":/icons/qterminal.png" ) );
}

void CTSettingsDialog::saveShell( QString sh ) {

	if ( exists( sh ) and isExecutable( sh ) ) {
		settings.setValue( "Shell", sh );
		settings.sync();
	}
}

void CTSettingsDialog::setColorScheme() {

	QString colorScheme = colorSchemesCombo->currentText();
	settings.setValue( "ColorScheme", colorScheme );
	settings.sync();
}

void CTSettingsDialog::setFont( QFont font ) {

	font.setPointSize( fontSizeSpin->value() );

	settings.setValue( "Font", font );
	settings.sync();
}

void CTSettingsDialog::setFont( int size ) {

	QFont font( fontCombo->currentFont() );
	font.setPointSize( size );

	settings.setValue( "Font", font );
	settings.sync();
}
