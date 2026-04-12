cmake_minimum_required(VERSION 3.16)
project(lab_01)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/release)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)

set(CMAKE_PREFIX_PATH /opt/qt6-minimal)

if(NOT WIN32)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++ -Wl,--strip-all")
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)
find_package(Threads REQUIRED)

set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(CLI_DIR ${SRC_DIR}/cli)
set(GUI_DIR ${SRC_DIR}/gui)
set(LOGIC_DIR ${SRC_DIR}/logic)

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
    ${GUI_DIR}/graphics.cpp
    ${GUI_DIR}/table_op.cpp
)

add_executable(app-cli ${CLI_SOURCES} ${LOGIC_SOURCES})
target_include_directories(app-cli PRIVATE ${CLI_DIR} ${LOGIC_DIR})
target_link_libraries(app-cli Qt6::Core Threads::Threads)
if(NOT WIN32)
    target_link_libraries(app-cli dl)
endif()

add_executable(app-cli-linux-x64-coverage ${CLI_SOURCES} ${LOGIC_SOURCES})
target_include_directories(app-cli-linux-x64-coverage PRIVATE ${CLI_DIR} ${LOGIC_DIR})
target_link_libraries(app-cli-linux-x64-coverage Qt6::Core Threads::Threads)
target_compile_options(app-cli-linux-x64-coverage PRIVATE --coverage -fprofile-arcs -ftest-coverage)
target_link_options(app-cli-linux-x64-coverage PRIVATE --coverage)
if(NOT WIN32)
    target_link_libraries(app-cli-linux-x64-coverage dl)
endif()

add_executable(app-gui ${GUI_SOURCES} ${LOGIC_SOURCES})
target_include_directories(app-gui PRIVATE ${GUI_DIR} ${LOGIC_DIR} ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(app-gui Qt6::Widgets Qt6::Core Qt6::Gui Threads::Threads)
if(NOT WIN32)
    target_link_libraries(app-gui dl)
endif()

if(WIN32)
    set_target_properties(app-cli app-gui PROPERTIES SUFFIX ".exe")
else()
    set_target_properties(app-cli PROPERTIES SUFFIX "-linux-x64")
    set_target_properties(app-gui PROPERTIES SUFFIX "-linux-x64")
endif()