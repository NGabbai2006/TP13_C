#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_TP13_C.h"
#include <QSerialPort>
#include <QSerialPortInfo>


class TP13_C : public QMainWindow
{
    Q_OBJECT

public:
    TP13_C(QWidget *parent = nullptr);
    ~TP13_C();

private:
    Ui::TP13_CClass ui;
    QSerialPort* port;

public slots:
    void onSerialPortReadyRead();
    void onSendMessageButtonClicked();
    void onOpenPortButtonClicked();

};

