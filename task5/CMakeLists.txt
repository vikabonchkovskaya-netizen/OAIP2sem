cmake_minimum_required(VERSION 3.16)

project(task5 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Найти Qt
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Исходные файлы (БЕЗ .ui!)
set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
)

# === СОЗДАЁМ ЦЕЛЕВОЙ ОБЪЕКТ (просто, без сложных условий) ===
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(FileExplorerApp
        ${PROJECT_SOURCES}
    )
else()
    add_executable(FileExplorerApp
        ${PROJECT_SOURCES}
    )
endif()
# ===========================================================

# === ТЕПЕРЬ ПОДКЛЮЧАЕМ БИБЛИОТЕКИ (целевой объект уже существует!) ===
target_link_libraries(FileExplorerApp PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Настройки для Windows
set_target_properties(FileExplorerApp PROPERTIES
    WIN32_EXECUTABLE TRUE
)

# Установка
include(GNUInstallDirs)
install(TARGETS FileExplorerApp
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
