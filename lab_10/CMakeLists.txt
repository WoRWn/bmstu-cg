cmake_minimum_required(VERSION 3.16)
project(Lab10FloatingHorizon VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(app-gui
    src/gui/main_gui.cpp
    src/gui/mainwindow.cpp
    src/gui/mainwindow.h
    src/gui/mainwindow.ui
    src/logic/geometry.cpp
    src/logic/geometry.h
    src/logic/surfaces.cpp
    src/logic/surfaces.h
)

target_include_directories(app-gui PRIVATE src/gui src/logic)

target_link_libraries(app-gui PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

add_executable(unit-tests-coverage
    tests/unit_tests.cpp
    src/logic/geometry.cpp
    src/logic/geometry.h
    src/logic/surfaces.cpp
    src/logic/surfaces.h
)

target_include_directories(unit-tests-coverage PRIVATE src/logic)

target_link_libraries(unit-tests-coverage PRIVATE
    Qt6::Core
    Qt6::Gui
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(unit-tests-coverage PRIVATE --coverage -O0 -g)
    target_link_options(unit-tests-coverage PRIVATE --coverage)
endif()

enable_testing()
add_test(NAME UnitTests COMMAND unit-tests-coverage)