cmake_minimum_required(VERSION 3.16)
project(lab_01)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/release)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)

if(NOT WIN32)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-rpath,/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu")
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
target_link_options(app-cli PRIVATE -Wl,--as-needed)

add_executable(app-gui ${GUI_SOURCES} ${LOGIC_SOURCES})
target_include_directories(app-gui PRIVATE ${GUI_DIR} ${LOGIC_DIR} ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(app-gui Qt6::Widgets Qt6::Core Qt6::Gui Threads::Threads)
target_link_options(app-gui PRIVATE -Wl,--as-needed)

if(WIN32)
    set_target_properties(app-cli app-gui PROPERTIES SUFFIX ".exe")
else()
    set_target_properties(app-cli PROPERTIES SUFFIX "-linux-x64")
    set_target_properties(app-gui PROPERTIES SUFFIX "-linux-x64")
endif()