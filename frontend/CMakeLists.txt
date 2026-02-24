cmake_minimum_required(VERSION 3.16)
project(StockTracker LANGUAGES CXX)

set(CMAKE_PREFIX_PATH "C:/Qt/6.9.0/mingw_64/lib/cmake/Qt6") 

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS 
    Core 
    Gui 
    Widgets 
    Charts 
    Network
)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

include_directories(
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/helpers
    ${PROJECT_SOURCE_DIR}/models
    ${PROJECT_SOURCE_DIR}/views
)

file(GLOB_RECURSE SOURCES
    ${PROJECT_SOURCE_DIR}/main.cpp
    ${PROJECT_SOURCE_DIR}/helpers/*.cpp
    ${PROJECT_SOURCE_DIR}/views/*.cpp
)

file(GLOB_RECURSE HEADERS
    ${PROJECT_SOURCE_DIR}/helpers/*.h
    ${PROJECT_SOURCE_DIR}/models/*.h
    ${PROJECT_SOURCE_DIR}/views/*.h
    ${PROJECT_SOURCE_DIR}/config.h
)

add_executable(StockTracker ${SOURCES} ${HEADERS})

target_link_libraries(StockTracker 
    Qt6::Core 
    Qt6::Gui 
    Qt6::Widgets 
    Qt6::Charts 
    Qt6::Network
)
