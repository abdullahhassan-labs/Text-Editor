cmake_minimum_required(VERSION 3.16)

project(TextEditor)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(TextEditor
    main.cpp
    mainwindow.cpp
    connections.cpp
)
target_link_libraries(TextEditor
    PRIVATE Qt6::Widgets
)