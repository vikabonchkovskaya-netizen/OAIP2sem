cmake_minimum_required(VERSION 3.16)

project(LabWork2_Date
    VERSION 1.0
    DESCRIPTION "Лабораторная работа №2 - Работа с датами"
    LANGUAGES CXX
)

# Стандарт C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)  # Автоматический MOC для Qt
set(CMAKE_AUTORCC ON)  # Автоматический RCC для ресурсов
set(CMAKE_AUTOUIC ON)  # Автоматический UIC для форм

# Находим Qt
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# Исходники
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    date.cpp
    date.h
)

# Для Qt 6.3+ используем qt_add_executable
if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(${PROJECT_NAME}
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    add_executable(${PROJECT_NAME}
        ${PROJECT_SOURCES}
    )
endif()

# Подключаем библиотеки
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

# Настройки для Windows
if(WIN32)
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        _CRT_SECURE_NO_WARNINGS
    )
endif()

# Копирование файла с датами в папку сборки
file(COPY ${CMAKE_SOURCE_DIR}/dates.txt
     DESTINATION ${CMAKE_BINARY_DIR})

# Финализация для Qt 6.3+
if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_finalize_executable(${PROJECT_NAME})
endif()
