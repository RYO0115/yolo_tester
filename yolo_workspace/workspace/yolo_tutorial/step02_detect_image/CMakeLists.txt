cmake_minimum_required(VERSION 3.16)
project(step02_detect_image CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(detect_image detect_image.cpp)
# 共有ヘッダ common/yolo.hpp を使えるようにする
target_include_directories(detect_image PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common)
target_link_libraries(detect_image PRIVATE ${OpenCV_LIBS})
