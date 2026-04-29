cmake_minimum_required(VERSION 3.16)
project(GeometricFigures)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(GeometricFigures
    main.cpp
    mainwindow.cpp
    figure.cpp
    circle.cpp
    rectangle.cpp
    square.cpp
    triangle.cpp
    rhombus.cpp
    hexagon.cpp
    star.cpp
    trapezoid.cpp
    figure.h
    circle.h
    rectangle.h
    square.h
    triangle.h
    rhombus.h
    hexagon.h
    star.h
    trapezoid.h
    mainwindow.h
)

target_link_libraries(GeometricFigures PRIVATE Qt6::Widgets)
