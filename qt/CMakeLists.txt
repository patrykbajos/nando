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
    about_dialog.cpp
    about_dialog.ui
    chip_db.cpp
    chip_info.cpp
    clickcombobox.cpp
    dataviewer.cpp
    err.cpp
    firmware_update_dialog.cpp
    firmware_update_dialog.ui
    logger.cpp
    main.cpp
    main_window.cpp
    main_window.ui
    parallel_chip_db.cpp
    parallel_chip_db_dialog.cpp
    parallel_chip_db_dialog.ui
    parallel_chip_db_table_model.cpp
    parallel_chip_info.cpp
    programmer.cpp
    reader.cpp
    serial_port.cpp
    settings_programmer_dialog.cpp
    settings_programmer_dialog.ui
    spi_chip_db.cpp
    spi_chip_db_dialog.cpp
    spi_chip_db_dialog.ui
    spi_chip_db_table_model.cpp
    spi_chip_info.cpp
    writer.cpp)
target_link_libraries(nando-gui Qt5::Widgets Qt5::SerialPort)
target_include_directories(nando-gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(nando-gui PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/nando-gui_autogen/include)
target_compile_definitions(nando-gui PRIVATE $<$<CONFIG:Release>:QT_NO_DEBUG_OUTPUT>)

# Interface Test
add_executable(nando-gui-test-if tests/if.cpp cmd.h)
target_link_libraries(nando-gui-test-if Qt5::Test)
target_include_directories(nando-gui-test-if PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME nando-gui-test-if COMMAND nando-gui-test-if)
