cmake_minimum_required(VERSION 3.16)

project(SnakeGame VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Models library
add_library(Models STATIC
    models/src/position.cpp
    models/src/snake.cpp
    models/src/food.cpp
    models/src/board.cpp
    models/src/game.cpp
    models/inc/gameState.hpp
)

target_include_directories(Models PUBLIC
    ${CMAKE_SOURCE_DIR}/models/inc
)

# Controllers library
add_library(Controllers STATIC
    controllers/src/controller.cpp
    controllers/inc/controller.hpp
)

target_include_directories(Controllers PUBLIC
    ${CMAKE_SOURCE_DIR}/controllers/inc
    ${CMAKE_SOURCE_DIR}/models/inc
)

target_link_libraries(Controllers PUBLIC
    Qt${QT_VERSION_MAJOR}::Widgets
    Models
)

# Views library
add_library(Views STATIC
    views/src/view.cpp
    views/inc/view.hpp
)

target_include_directories(Views PUBLIC
    ${CMAKE_SOURCE_DIR}/views/inc
    ${CMAKE_SOURCE_DIR}/controllers/inc
    ${CMAKE_SOURCE_DIR}/models/inc
)

target_link_libraries(Views PUBLIC
    Qt${QT_VERSION_MAJOR}::Widgets
    Controllers
    Models
)

set_target_properties(Views PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

# Main application
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(SnakeGame
        MANUAL_FINALIZATION
        main.cpp
    )
else()
    add_executable(SnakeGame
        main.cpp
    )
endif()

target_link_libraries(SnakeGame PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Views
    Controllers
    Models
)

target_include_directories(SnakeGame PRIVATE
    ${CMAKE_SOURCE_DIR}/views/inc
    ${CMAKE_SOURCE_DIR}/controllers/inc
    ${CMAKE_SOURCE_DIR}/models/inc
)

# Bundle settings
if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.SnakeGame)
endif()

set_target_properties(SnakeGame PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# Installation
include(GNUInstallDirs)
install(TARGETS SnakeGame Models Controllers Views
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(SnakeGame)
endif()