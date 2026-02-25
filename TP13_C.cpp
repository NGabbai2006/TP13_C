#include "TP13_C.h"

TP13_C::TP13_C(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    QList<QSerialPortInfo> availablePorts = QSerialPortInfo::availablePorts();

	for (int i = 0; i < availablePorts.size(); ++i) {
        QSerialPortInfo info = availablePorts[i];
        ui.comboBox_port->addItem(info.portName(), QVariant(info.portName()));

    }

}

TP13_C::~TP13_C()
{}

void TP13_C::onSerialPortReadyRead()
{
    QByteArray data = port->read(port->bytesAvailable());
    QString str(data);
    ui.textEdit_donnees->insertPlainText(str);
}

void TP13_C::onSendMessageButtonClicked()
{
    if (port->isOpen())
    {
		QString message = ui.lineEdit_envoi->text();
        port->write(ui.lineEdit_envoi->text().toStdString().c_str());
		ui.textEdit_donnees->insertPlainText("Message envoye : " + message + "\n");
		//ui.lineEdit_envoi->clear(); 
    }
}

void TP13_C::onOpenPortButtonClicked()
{
    if (ui.comboBox_port->currentIndex() >= 0)
    {
        port = new QSerialPort(ui.comboBox_port->currentText());
        QObject::connect(port, SIGNAL(readyRead()), this, SLOT(onSerialPortReadyRead()));
        port->setBaudRate(9600);
        port->setDataBits(QSerialPort::DataBits::Data8);
        port->setParity(QSerialPort::Parity::NoParity);
        port->setStopBits(QSerialPort::StopBits::OneStop);
        if (port->open(QIODevice::OpenModeFlag::ExistingOnly | QIODevice::OpenModeFlag::ReadWrite))
        {
            ui.label_status->setText("Status port : Ouvert");
        }
    }
}