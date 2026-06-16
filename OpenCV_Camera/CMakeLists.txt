cmake_minimum_required(VERSION 3.10)

project(OpenCV_Camera C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CXX_COMPILE_FEATURES "")

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(camera src/camera.c)

target_link_libraries(camera ${OpenCV_LIBS})