cmake_minimum_required(VERSION 3.5)

project(ConsoleApp VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)

add_executable(ConsoleApp
    main.cpp
    task1.cpp
    task2.cpp
    task3.cpp
    task4.cpp
)

target_link_libraries(ConsoleApp PRIVATE Qt${QT_VERSION_MAJOR}::Core)
