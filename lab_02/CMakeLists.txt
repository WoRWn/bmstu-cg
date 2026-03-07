cmake_minimum_required(VERSION 3.10)
project(lab_02)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/release)

set(SOURCES
    src/gui/main_gui.cpp
    src/gui/mainwindow.cpp
    src/logic/geometry.cpp
    src/gui/graphics.cpp
)

set(HEADERS
    src/gui/mainwindow.h
    src/logic/geometry.h
)

set(FORMS
    src/gui/mainwindow.ui
)

add_executable(app_gui ${SOURCES} ${HEADERS} ${FORMS})

target_include_directories(app_gui PRIVATE 
    src/gui 
    src/logic
)

set_target_properties(app_gui PROPERTIES OUTPUT_NAME "app_gui.exe")

target_link_libraries(app_gui PRIVATE Qt6::Widgets)