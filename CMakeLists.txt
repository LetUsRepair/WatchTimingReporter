cmake_minimum_required(VERSION 3.21)

# Single source of truth for versioning (used by C++ and later by GitHub Actions)
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" APP_VERSION_STR LIMIT_COUNT 1)
string(STRIP "${APP_VERSION_STR}" APP_VERSION_STR)

project(WatchTimingReporter VERSION ${APP_VERSION_STR} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Gui)

add_executable(WatchTimingReporter WIN32
    main.cpp
    MainWindow.h
    MainWindow.cpp
)

target_compile_definitions(WatchTimingReporter PRIVATE
    APP_VERSION="${PROJECT_VERSION}"
)

target_link_libraries(WatchTimingReporter PRIVATE
    Qt6::Widgets
    Qt6::Gui
)
