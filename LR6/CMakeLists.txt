cmake_minimum_required(VERSION 3.16)

project(LR6 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Найти Qt6 (или Qt5 если Qt6 не установлен)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Исходные файлы
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

# Для Qt6
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(LR6
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    # Для Qt5
    add_executable(LR6
        ${PROJECT_SOURCES}
    )
endif()

# Подключить модули Qt
target_link_libraries(LR6 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Для macOS задать имя приложения
set_target_properties(LR6 PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# Финализация для Qt6
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_finalize_executable(LR6)
endif()
