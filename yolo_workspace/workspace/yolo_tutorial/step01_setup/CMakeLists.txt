cmake_minimum_required(VERSION 3.16)
project(step01_setup CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(check_env check_env.cpp)
target_link_libraries(check_env PRIVATE ${OpenCV_LIBS})
target_include_directories(check_env PRIVATE ${OpenCV_INCLUDE_DIRS})
