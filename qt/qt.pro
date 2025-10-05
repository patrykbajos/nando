#  Copyright (C) 2020 NANDO authors
#  This program is free software; you can redistribute it and/or modify
#  it under the terms of the GNU General Public License version 3.
#

#-------------------------------------------------
#
# Project created by QtCreator 2017-03-05T00:55:08
#
#-------------------------------------------------

QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets serialport

TARGET = nando
TEMPLATE = app

# debian vars 
DESTDIR = ../bin
MOC_DIR = ../build/moc
RCC_DIR = ../build/rcc
UI_DIR = ../build/ui
unix:OBJECTS_DIR = ../build/o/unix

SOURCES += \
    main.cpp \
    main_window.cpp \
    logger.cpp \
    ui/clickcombobox.cpp \
    ui/dataviewer.cpp \
    dialogs/about_dialog.cpp \
    dialogs/firmware_update_dialog.cpp \
    dialogs/settings_programmer_dialog.cpp \
    dialogs/parallel_chip_db_dialog.cpp \
    dialogs/spi_chip_db_dialog.cpp \
    db/chip_db.cpp \
    db/chip_info.cpp \
    db/parallel/parallel_chip_db.cpp \
    db/parallel/parallel_chip_db_table_model.cpp \
    db/parallel/parallel_chip_info.cpp \
    db/spi/spi_chip_db.cpp \
    db/spi/spi_chip_db_table_model.cpp \
    db/spi/spi_chip_info.cpp \
    io/programmer.cpp \
    io/err.cpp \
    io/serial_port.cpp \
    io/reader.cpp \
    io/writer.cpp

HEADERS += main_window.h \
    version.h \
    settings.h \
    logger.h \
    ui/dataviewer.h \
    ui/clickcombobox.h \
    dialogs/about_dialog.h \
    dialogs/firmware_update_dialog.h \
    dialogs/settings_programmer_dialog.h \
    dialogs/parallel_chip_db_dialog.h \
    dialogs/spi_chip_db_dialog.h \
    db/chip_db.h \
    db/chip_info.h \
    db/parallel/parallel_chip_db.h \
    db/parallel/parallel_chip_db_table_model.h \
    db/parallel/parallel_chip_info.h \
    db/spi/spi_chip_db.h \
    db/spi/spi_chip_db_table_model.h \
    db/spi/spi_chip_info.h \
    io/programmer.h \
    io/sync_buffer.h \
    io/cmd.h \
    io/err.h \
    io/serial_port.h \
    io/reader.h \
    io/writer.h

FORMS += main_window.ui \
    dialogs/parallel_chip_db_dialog.ui \
    dialogs/settings_programmer_dialog.ui \
    dialogs/about_dialog.ui \
    dialogs/firmware_update_dialog.ui \
    dialogs/spi_chip_db_dialog.ui

QMAKE_CXXFLAGS += -std=c++11 -Wextra -Werror
DEFINES_RELEASE += DQT_NO_DEBUG_OUTPUT
mingw:QMAKE_CXXFLAGS += -mno-ms-bitfields

DISTFILES += \
    nando_parallel_chip_db.csv \
    nando_spi_chip_db.csv

install_conf.path = $$DESTDIR
install_conf.files += $$PWD/nando_parallel_chip_db.csv \
    $$PWD/nando_spi_chip_db.csv

INSTALLS += install_conf

RESOURCES += \
    res/nando.qrc

RC_ICONS = res/icons/app.ico
