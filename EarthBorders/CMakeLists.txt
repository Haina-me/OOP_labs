cmake_minimum_required(VERSION 3.16)
project(EarthBorders LANGUAGES CXX)

set(CMAKE_PREFIX_PATH "D:/Qt/6.12.0/msvc2022_64")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(EarthBorders
        src/main.cpp
        src/Country.h
        src/Country.cpp
        src/WorldMap.h
        src/WorldMap.cpp
        src/MapWidget.h
        src/MapWidget.cpp
        src/AttributeDialog.h
        src/AttributeDialog.cpp
        src/MainWindow.h
        src/MainWindow.cpp
)

target_link_libraries(EarthBorders PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

add_custom_command(TARGET EarthBorders POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:EarthBorders>/data
)
