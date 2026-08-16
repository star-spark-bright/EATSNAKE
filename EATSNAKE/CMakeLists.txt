cmake_minimum_required(VERSION 3.16)

project(EATSnake VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(EATSNAKE_SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/snakegame.cpp
    src/snakegame.h
    src/gameboard.cpp
    src/gameboard.h
)

add_executable(EATSnake ${EATSNAKE_SOURCES})
target_link_libraries(EATSnake PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Keep generated executables and debug symbols together in the requested bin folder.
set_target_properties(EATSnake PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/bin"
    PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
    PDB_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/bin"
    PDB_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/bin"
)
