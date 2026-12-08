cmake_minimum_required(VERSION 3.20)
project(Lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

set(CMAKE_PREFIX_PATH "D:/Qt/6.12.0/msvc2022_64")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)

add_executable(Lab6
        lab6/main.cpp
        lab6/Lab6Window.h
        lab6/Lab6Window.cpp
        lab6/inputDialog.h
        lab6/inputDialog.cpp
)
target_link_libraries(Lab6 PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network)

add_executable(Object2
        object2/main.cpp
        object2/object2Window.h
        object2/object2Window.cpp
)
target_link_libraries(Object2 PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network)

add_executable(Object3
        object3/main.cpp
        object3/object3Window.h
        object3/object3Window.cpp
)
target_link_libraries(Object3 PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network)

add_dependencies(Lab6 Object2 Object3)