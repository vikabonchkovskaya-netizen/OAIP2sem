cmake_minimum_required(VERSION 3.16)

project(LR4 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(LR4
    main.cpp
    task5.cpp
    task5.h
    task4.h
)

target_link_libraries(LR4 PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

if(WIN32)
    set_target_properties(LR4 PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()
