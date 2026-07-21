cmake_minimum_required(VERSION 3.16)
project(step03_detect_video CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(detect_video detect_video.cpp)
target_include_directories(detect_video PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common)
target_link_libraries(detect_video PRIVATE ${OpenCV_LIBS})
