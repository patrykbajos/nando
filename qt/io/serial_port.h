/*  Copyright (C) 2020 NANDO authors
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License version 3.
 */

#ifndef SERIAL_PORT_H
#define SERIAL_PORT_H

#include <QSerialPort>
#include <QTimer>
#include <QThread>

namespace boost
{
namespace system
{
typedef int error_code;
}
}

#include <iostream>
#include <functional>

class SerialPort : public QObject
{
    Q_OBJECT

private:
    QSerialPort serial;
    QTimer* timeoutTimer;
    std::function<void(int)> readCb;
    char* asyncBuffer;
    int asyncBufferSize;

    // Prevent copying
    SerialPort(const SerialPort &p);
    SerialPort &operator=(const SerialPort &p);

private slots:
    void onRead();
    void onReadWithTimeout();
    void onTimeout();

public:
    SerialPort();
    virtual ~SerialPort();

    bool start(const char *portName, int baudRate);
    void stop();

    int write(const char *buf, int size);
    int read(char *buf, int size);
    int asyncRead(char *buf, int size, std::function<void(int)> cb);
    int asyncReadWithTimeout(char *buf, int size, std::function<void(int)> cb, int timeout);
};

#endif // SERIAL_PORT_H
