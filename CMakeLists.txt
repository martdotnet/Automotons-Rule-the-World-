cmake_minimum_required(VERSION 3.15)

project(MyProject VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)
configure_file(${CMAKE_SOURCE_DIR}/moton/main.mtn
               ${CMAKE_BINARY_DIR}/main.mtn COPYONLY)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    include/**/*.cpp
)
add_executable(my_project ${SOURCES})