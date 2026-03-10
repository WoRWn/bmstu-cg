cmake_minimum_required(VERSION 3.10)
project(lab_02)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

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

add_executable(app-gui ${SOURCES} ${HEADERS} ${FORMS})
target_include_directories(app-gui PRIVATE src/gui src/logic)
target_link_libraries(app-gui PRIVATE Qt6::Widgets)

add_executable(unit-tests-coverage tests/unit_tests.cpp src/logic/geometry.cpp)
target_include_directories(unit-tests-coverage PRIVATE src/logic)
target_link_libraries(unit-tests-coverage PRIVATE Qt6::Widgets)