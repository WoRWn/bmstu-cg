cmake_minimum_required(VERSION 3.16)
project(lab_04)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/release)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)

set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(CLI_DIR ${SRC_DIR}/cli)
set(GUI_DIR ${SRC_DIR}/gui)
set(LOGIC_DIR ${SRC_DIR}/logic)
set(TEST_DIR ${CMAKE_SOURCE_DIR}/tests)

set(LOGIC_SOURCES
    ${LOGIC_DIR}/geometry.cpp
)

set(CLI_SOURCES
    ${CLI_DIR}/main_cli.cpp
    ${CLI_DIR}/json_io.cpp
)

set(GUI_SOURCES
    ${GUI_DIR}/main_gui.cpp
    ${GUI_DIR}/mainwindow.cpp
    ${GUI_DIR}/mainwindow.ui
)

add_executable(app-cli
    ${CLI_SOURCES}
    ${LOGIC_SOURCES}
)

target_include_directories(app-cli PRIVATE
    ${CLI_DIR}
    ${LOGIC_DIR}
)

target_link_libraries(app-cli
    Qt6::Core
    Qt6::Gui
)

add_executable(app-gui
    ${GUI_SOURCES}
    ${LOGIC_SOURCES}
)

target_include_directories(app-gui PRIVATE
    ${GUI_DIR}
    ${LOGIC_DIR}
)

target_link_libraries(app-gui
    Qt6::Core
    Qt6::Widgets
    Qt6::Gui
)

add_executable(unit-tests-coverage
    ${TEST_DIR}/unit_tests.cpp
    ${LOGIC_SOURCES}
)

target_include_directories(unit-tests-coverage PRIVATE
    ${TEST_DIR}
    ${LOGIC_DIR}
)

target_link_libraries(unit-tests-coverage
    Qt6::Core
    Qt6::Gui
)

set_target_properties(app-cli app-gui PROPERTIES SUFFIX "-linux-x64")