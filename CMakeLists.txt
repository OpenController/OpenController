cmake_minimum_required(VERSION 3.24)
project(OpenController VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

# Find hidapi
find_package(hidapi CONFIG REQUIRED)

# Source files
set(SOURCES
    src/main.cpp
    src/ui/MainWindow.cpp
    src/ui/SimpleMode.cpp
    src/ui/AdvancedMode.cpp
    src/ui/SettingsDialog.cpp
    src/network/ConnectionManager.cpp
    src/controller/HidManager.cpp
)

set(HEADERS
    src/ui/MainWindow.h
    src/ui/SimpleMode.h
    src/ui/AdvancedMode.h
    src/ui/SettingsDialog.h
    src/network/ConnectionManager.h
    src/controller/HidManager.h
)

# Executable
add_executable(opencontroller WIN32 ${SOURCES} ${HEADERS})

target_link_libraries(opencontroller PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
    hidapi::hidapi
)

install(TARGETS opencontroller RUNTIME DESTINATION bin)