cmake_minimum_required(VERSION 3.22)
project(nando-gui)

set(CMAKE_CXX_STANDARD 11)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
enable_testing(true)

find_package(Qt5 COMPONENTS Widgets REQUIRED)
find_package(Qt5 COMPONENTS SerialPort REQUIRED)    
find_package(Qt5 COMPONENTS Test REQUIRED)    

add_executable(nando-gui
    # General
    main.cpp
    res/nando.qrc
    main_window.cpp
    main_window.ui
    logger.cpp
    # Dialogs
    dialogs/about_dialog.cpp
    dialogs/about_dialog.ui
    dialogs/firmware_update_dialog.cpp
    dialogs/firmware_update_dialog.ui
    dialogs/parallel_chip_db_dialog.cpp
    dialogs/parallel_chip_db_dialog.ui
    dialogs/settings_programmer_dialog.cpp
    dialogs/settings_programmer_dialog.ui
    dialogs/spi_chip_db_dialog.cpp
    dialogs/spi_chip_db_dialog.ui
    # DB
    db/chip_db.cpp
    db/chip_info.cpp
    db/parallel/parallel_chip_db.cpp
    db/parallel/parallel_chip_db_table_model.cpp
    db/parallel/parallel_chip_info.cpp
    db/spi/spi_chip_db.cpp
    db/spi/spi_chip_db_table_model.cpp
    db/spi/spi_chip_info.cpp
    # UI
    ui/clickcombobox.cpp
    ui/dataviewer.cpp
    # IO
    io/programmer.cpp
    io/err.cpp
    io/reader.cpp
    io/writer.cpp
    io/serial_port.cpp
    )
target_link_libraries(nando-gui Qt5::Widgets Qt5::SerialPort)
target_include_directories(nando-gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(nando-gui PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/nando-gui_autogen/include)
target_compile_definitions(nando-gui PRIVATE $<$<CONFIG:Release>:QT_NO_DEBUG_OUTPUT>)

# Interface Test
add_executable(nando-gui-test-if tests/if.cpp)
target_link_libraries(nando-gui-test-if Qt5::Test)
target_include_directories(nando-gui-test-if PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME nando-gui-test-if COMMAND nando-gui-test-if)
