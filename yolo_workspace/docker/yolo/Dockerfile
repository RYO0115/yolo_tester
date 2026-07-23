# YOLO (C++ / OpenCV DNN) チュートリアル用イメージ
#
# ・推論本体は C++ (OpenCV の dnn モジュール) で実装する
# ・モデルを ONNX に書き出す一度きりの作業のためだけに Python(ultralytics)も入れる
#
# 【重要】OpenCV のバージョンについて
# Ubuntu 24.04 の apt が提供する libopencv-dev は 4.6.0 で、YOLOv8 の ONNX
# (検出ヘッド model.22 の Add ノード)を dnn で読み込めず実行時に落ちる。
# YOLOv8 に対応したのは OpenCV 4.7 以降なので、ここではソースから 4.9.0 を
# ビルドして使う。これにより既存の C++ コードをそのまま動かせる。
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

# C++ ビルド環境 + OpenCV のビルドに必要な依存 + モデル書き出し用の Python
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    clang \
    clang-format \
    gdb \
    git \
    vim \
    wget \
    ca-certificates \
    pkg-config \
    ffmpeg \
    # 画像入出力 (imgcodecs)
    libjpeg-dev \
    libpng-dev \
    libtiff-dev \
    # 動画入出力 (videoio) 用の FFmpeg 開発ライブラリ
    libavcodec-dev \
    libavformat-dev \
    libswscale-dev \
    libavutil-dev \
    # モデル書き出し用 Python
    python3 \
    python3-venv \
    python3-pip \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# --- OpenCV 4.9.0 をソースからビルド ---------------------------------------
# YOLOv8 を dnn で動かすため 4.7 以上が必須。tutorial で使うモジュールだけに
# 絞り (core/imgproc/imgcodecs/videoio/dnn)、GUI(highgui)・contrib・CUDA は
# 入れずにビルド時間とイメージサイズを抑える。
ENV OPENCV_VERSION=4.9.0
RUN cd /tmp && \
    wget -q -O opencv.tar.gz https://github.com/opencv/opencv/archive/refs/tags/${OPENCV_VERSION}.tar.gz && \
    tar xf opencv.tar.gz && \
    cmake -S opencv-${OPENCV_VERSION} -B opencv-build \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/usr/local \
        -DBUILD_LIST=core,imgproc,imgcodecs,videoio,dnn \
        -DWITH_FFMPEG=ON \
        -DBUILD_opencv_python2=OFF \
        -DBUILD_opencv_python3=OFF \
        -DBUILD_EXAMPLES=OFF \
        -DBUILD_TESTS=OFF \
        -DBUILD_PERF_TESTS=OFF \
        -DBUILD_DOCS=OFF \
        -DWITH_CUDA=OFF \
        -DOPENCV_GENERATE_PKGCONFIG=ON && \
    cmake --build opencv-build -j"$(nproc)" && \
    cmake --install opencv-build && \
    ldconfig && \
    rm -rf /tmp/opencv.tar.gz /tmp/opencv-${OPENCV_VERSION} /tmp/opencv-build

# モデルを ONNX に書き出すためだけの Python 環境。
# torch は CPU 版を明示的に入れて、巨大な CUDA 版が入らないようにする。
ENV VENV=/opt/venv
RUN python3 -m venv $VENV
ENV PATH="$VENV/bin:$PATH"
RUN pip install --no-cache-dir --index-url https://download.pytorch.org/whl/cpu \
        torch torchvision \
    && pip install --no-cache-dir ultralytics onnx onnxslim onnxruntime

# step04(データ収集)で YouTube 動画からフレームを切り抜くのに使う。
# 動画のダウンロードは ffmpeg(すでに導入済み)と yt-dlp で行う。
RUN pip install --no-cache-dir yt-dlp

# ultralytics のキャッシュ/設定をワークスペース内に固定
ENV YOLO_CONFIG_DIR=/workspace/.ultralytics

WORKDIR /workspace/yolo_tutorial

CMD ["sleep", "infinity"]
