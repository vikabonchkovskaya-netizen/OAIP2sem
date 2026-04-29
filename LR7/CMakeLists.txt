cmake_minimum_required(VERSION 3.16)
project(LR7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt_standard_project_setup()

qt_add_executable(LR7
    main.cpp
    mainwindow.cpp
    mainwindow.h
    projecttask.h
    task1.h
    task1.cpp
    task2.h
    task2.cpp
    task3.h
    task3.cpp
    task4.h
    task4.cpp
    task5.h
    task5.cpp
)

target_link_libraries(LR7 PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

set_target_properties(LR7 PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)

qt_generate_deploy_app_script(
    TARGET LR7
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
