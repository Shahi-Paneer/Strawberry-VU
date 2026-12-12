cmake_minimum_required(VERSION 3.16)

project(strawberry-vu VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Locate Qt 6
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Define executable
add_executable(strawberry-vu
    src/main.cpp
    src/vumeter.cpp
    src/audioprocessor.cpp
    src/audiocapture.cpp
    src/chassis.cpp
    include/audiocapture.h
    assets/resources.qrc
)

target_include_directories(strawberry-vu PRIVATE include)

# Link Qt libraries
target_link_libraries(strawberry-vu PRIVATE Qt6::Widgets)