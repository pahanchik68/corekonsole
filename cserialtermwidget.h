#ifndef CSERIALTERMWIDGET_H
#define CSERIALTERMWIDGET_H

#include <QWidget>
#include <QSerialPort>
#include <QPlainTextEdit>

class ConsoleText;

namespace Ui {
	class CSerialTermWidget;
}

class CSerialTermWidget : public QWidget {
	Q_OBJECT
public:
	explicit CSerialTermWidget(QWidget *parent = nullptr);
	~CSerialTermWidget();

private slots:
	void on_serialPorts_currentIndexChanged(int index);

	void on_baudRate_currentIndexChanged(int index);

	void on_connect_clicked();

	void on_disconnect_clicked();

private:
	Ui::CSerialTermWidget *ui;
	QSerialPort *m_serial;

	void handleError(QSerialPort::SerialPortError error);
	void readData();
	void writeData(const QByteArray &data);
};

class ConsoleText : public QPlainTextEdit
{
	Q_OBJECT

public:
	explicit ConsoleText(QWidget *parent = nullptr);

signals:
	void inputData(const QByteArray &data);

protected:
	void keyPressEvent(QKeyEvent *event) override;
	void mousePressEvent(QMouseEvent *event) override;
	void mouseDoubleClickEvent(QMouseEvent *event) override;
	void contextMenuEvent(QContextMenuEvent *event) override;

};

#endif // CSERIALTERMWIDGET_H
