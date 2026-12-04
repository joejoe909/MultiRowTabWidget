cmake_minimum_required(VERSION 3.16)
project(MultiRowTabDemo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
# If using Qt5, change to: find_package(Qt5 REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    MultiRowTabWidget.cpp
    MultiRowTabWidget.h
    RowTab.cpp
    RowTab.h
    HiddenFirstTabBar.h
    resources.qrc
)

add_executable(MultiRowTabDemo ${PROJECT_SOURCES})

target_link_libraries(MultiRowTabDemo PRIVATE Qt6::Widgets)
# If using Qt5, change to: target_link_libraries(MultiRowTabDemo PRIVATE Qt5::Widgets)
