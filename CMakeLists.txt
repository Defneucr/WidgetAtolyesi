cmake_minimum_required(VERSION 3.16)
project(WidgetAtolyesi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.3 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(WidgetAtolyesi WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp mainwindow.h mainwindow.ui
)
target_link_libraries(WidgetAtolyesi PRIVATE Qt6::Widgets)
