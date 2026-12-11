cmake_minimum_required(VERSION 3.16)
project(opencv_bullet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV 4 REQUIRED)
message(STATUS "OpenCV ${OpenCV_VERSION} @ ${OpenCV_INCLUDE_DIRS}")

add_executable(bullet1 src/bullet1.cpp)
target_link_libraries(bullet1 PRIVATE ${OpenCV_LIBS})
