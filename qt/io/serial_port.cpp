/*  Copyright (C) 2020 NANDO authors
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License version 3.
 */

#include "serial_port.h"
#include <QDebug>

SerialPort::SerialPort() : QObject(nullptr)
{
    timeoutTimer = new QTimer(this);
    timeoutTimer->setSingleShot(true);
    
    asyncBuffer = nullptr;
    asyncBufferSize = 0;
    
    // Connect timeout timer
    connect(timeoutTimer, &QTimer::timeout, this, &SerialPort::onTimeout);
}

SerialPort::~SerialPort()
{
    stop();
}

int SerialPort::write(const char *buf, int size)
{
    qDebug() << "SerialPort::write(buf," << size << ")";

    if (!serial.isOpen()) {
        return -1;
    }
    
    QByteArray data(buf, size);

    QByteArray asHex = data.toHex();
    for(int i = 2, j = 0; i + j < asHex.size(); i += 2, j++) {
        asHex.insert(i + j, ' ');
    }
    qDebug() << asHex;

    qint64 bytesWritten = serial.write(data);
    qDebug() << bytesWritten << "bytes written and flushed" << serial.flush(); // Ensure data is written immediately
    
    return static_cast<int>(bytesWritten);
}

int SerialPort::read(char *buf, int size)
{
    qDebug() << "SerialPort::read(buf," << size << ")";

    if (!serial.isOpen()) {
        std::cerr << "Port is not opened" << std::endl;
        return -1;
    }

    qint64 bytesRead = serial.read(buf, size);
    qDebug() << bytesRead << "bytes read";

    QByteArray asHex = QByteArray(buf, bytesRead).toHex();
    for(int i = 2, j = 0; i + j < asHex.size(); i += 2, j++) {
        asHex.insert(i + j, ' ');
    }
    qDebug() << asHex;

    return static_cast<int>(bytesRead);
}

int SerialPort::asyncRead(char *buf, int size, std::function<void(int)> cb)
{
    qDebug() << "SerialPort::asyncRead(buf," << size << ")";

    if (!serial.isOpen() || !buf || size <= 0) {
        return -1;
    }
    
    // Store async read parameters
    asyncBuffer = buf;
    asyncBufferSize = size;
    readCb = cb;
    
    // Connect to readyRead signal for async reading
    connect(&serial, &QSerialPort::readyRead, this, &SerialPort::onRead);
    
    // Check if data is already available
    if (serial.bytesAvailable() > 0) {
        onRead();
    }
    
    return 0; // Success starting async operation
}

void SerialPort::onRead()
{
    qDebug() << "SerialPort::onRead()";

    if (!asyncBuffer || !readCb) {
        return;
    }
    
    qint64 available = serial.bytesAvailable();
    qDebug() << "bytesAvailable =" << available;
    if (available <= 0) {
        return;
    }

    int toRead = qMin(static_cast<int>(available), asyncBufferSize);
    qint64 actuallyRead = serial.read(asyncBuffer, toRead);
    qDebug() << "actuallyRead =" << actuallyRead;

    QByteArray data(asyncBuffer, actuallyRead);

    // Print read data as hex
    QByteArray asHex = data.toHex();
    for(int i = 2, j = 0; i + j < asHex.size(); i += 2, j++) {
        asHex.insert(i + j, ' ');
    }
    qDebug() << asHex;
    
    // Disconnect signal to prevent further calls
    serial.disconnect(this);
    
    // Call callback with number of bytes read
    auto callback = readCb;
    
    // Reset state
    asyncBuffer = nullptr;
    asyncBufferSize = 0;
    readCb = nullptr;
    
    // Execute callback
    callback(actuallyRead);
}

int SerialPort::asyncReadWithTimeout(char *buf, int size, std::function<void(int)> cb, int timeout)
{
    qDebug() << "SerialPort::asyncReadWithTimeout(buf," << size << "," << timeout << " sec)";

    if (!serial.isOpen() || !buf || size <= 0 || timeout <= 0) {
        return -1;
    }
    
    // Store async read parameters
    asyncBuffer = buf;
    asyncBufferSize = size;
    readCb = cb;
    
    // Connect to readyRead signal for async reading with timeout
    connect(&serial, &QSerialPort::readyRead, this, &SerialPort::onReadWithTimeout);
    
    // Start timeout timer
    timeoutTimer->start(timeout * 1000);
    
    // Check if data is already available
    if (serial.bytesAvailable() > 0) {
        onReadWithTimeout();
    }
    
    return 0;
}

void SerialPort::onReadWithTimeout()
{
    qDebug() << "SerialPort::onReadWithTimeout()";

    if (!asyncBuffer || !readCb) {
        return;
    }
    
    // Check available data
    qint64 available = serial.bytesAvailable();
    if (available <= 0) {
        qDebug() << "bytesAvailable =" << available;
        return;
    }

    // Disconnect signal to prevent further calls and stop timeout
    serial.disconnect(this);
    timeoutTimer->stop();

    int toRead = qMin(static_cast<int>(available), asyncBufferSize);
    qint64 actuallyRead = serial.read(asyncBuffer, toRead);
    qDebug() << "bytesAvailable =" << available << ", toRead =" << toRead << ", actuallyRead =" << actuallyRead;
    
    QByteArray data(asyncBuffer, actuallyRead);

    // Print read data as hex
    QByteArray asHex = data.toHex();
    for(int i = 2, j = 0; i + j < asHex.size(); i += 2, j++) {
        asHex.insert(i + j, ' ');
    }
    qDebug() << asHex;

    // Call callback with number of bytes read
    auto callback = readCb;

    // Reset state
    asyncBuffer = nullptr;
    asyncBufferSize = 0;
    readCb = nullptr;
        
    // Execute callback
    callback(actuallyRead);
}

void SerialPort::onTimeout()
{
    qDebug() << "SerialPort::onTimeout()";

    if (!readCb) {
        return;
    }
    
    // Disconnect signal to prevent further calls
    serial.disconnect(this);
    
    // Call callback with number of bytes read so far (may be partial)
    auto callback = readCb;
    
    // Reset state
    asyncBuffer = nullptr;
    asyncBufferSize = 0;
    readCb = nullptr;
    
    // Execute callback
    callback(-1);
}

bool SerialPort::start(const char *portName, int baudRate)
{
    qDebug() << "SerialPort::start(" << portName << "," << baudRate << ")";

    if (serial.isOpen()) {
        qDebug() << "Port already opened, closing first";
        serial.close();
    }
    
    serial.setPortName(QString::fromUtf8(portName));
    serial.setBaudRate(baudRate);
    serial.setDataBits(QSerialPort::Data8);
    serial.setParity(QSerialPort::NoParity);
    serial.setStopBits(QSerialPort::OneStop);
    serial.setFlowControl(QSerialPort::NoFlowControl);
    
    if (!serial.open(QIODevice::ReadWrite)) {
        qDebug() << "Failed to open serial port:" << serial.errorString();
        return false;
    }
    
    return true;
}

void SerialPort::stop()
{
    qDebug() << "SerialPort::stop()";

    // Stop any ongoing async operations
    timeoutTimer->stop();
    serial.disconnect();
    
    if (serial.isOpen()) {
        serial.close();
    }
    
    // Reset async state
    asyncBuffer = nullptr;
    asyncBufferSize = 0;
    readCb = nullptr;
}
