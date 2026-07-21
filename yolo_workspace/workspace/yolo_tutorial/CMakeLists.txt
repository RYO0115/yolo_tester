cmake_minimum_required(VERSION 3.16)
project(yolo_tutorial CXX)

# 全ステップをまとめてビルドしたいときのトップレベル設定。
# 各ステップは個別にもビルドできる(各ディレクトリの README を参照)。
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(step01_setup)
add_subdirectory(step02_detect_image)
add_subdirectory(step03_detect_video)
