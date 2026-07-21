# YOLO C++ チュートリアル

C++(OpenCV の dnn モジュール)で YOLOv8 の物体検出を動かすチュートリアルです。
ステップごとにディレクトリを分けてあります。順番に進めてください。

## ディレクトリ構成

| 場所 | 内容 |
|---|---|
| `common/` | 全ステップ共通の検出器ヘッダ (`yolo.hpp`) と `coco.names` |
| `models/` | モデルを ONNX に書き出す準備スクリプト(最初に 1 回実行) |
| `data/` | サンプル画像のダウンロードスクリプト |
| `step01_setup/` | OpenCV が C++ から使えるかの環境確認 |
| `step02_detect_image/` | 画像 1 枚の物体検出(中心となるステップ) |
| `step03_detect_video/` | 動画の各フレームに検出を適用 |

## 進め方

前提として Docker コンテナ内で作業します(次節参照)。コンテナ内で:

```bash
# 0) モデルとサンプル画像を用意(最初に一度だけ)
cd /workspace/yolo_tutorial/models && python export_model.py
cd /workspace/yolo_tutorial/data   && bash download_data.sh

# 1) 環境確認
cd /workspace/yolo_tutorial/step01_setup
cmake -S . -B build && cmake --build build && ./build/check_env

# 2) 画像の物体検出
cd /workspace/yolo_tutorial/step02_detect_image
cmake -S . -B build && cmake --build build && ./build/detect_image

# 3) 動画の物体検出
cd /workspace/yolo_tutorial/step03_detect_video
cmake -S . -B build && cmake --build build && ./build/detect_video ../data/your_video.mp4
```

全ステップをまとめてビルドしたい場合は、このディレクトリ直下の
`CMakeLists.txt` を使ってください:

```bash
cd /workspace/yolo_tutorial
cmake -S . -B build && cmake --build build
```

## Docker 環境

リポジトリのルート(`docker-compose.yml` がある場所)で操作します。

```bash
# YOLO 用コンテナをビルドして起動
docker compose up -d yolo

# コンテナに入る
docker compose exec yolo bash
# → /workspace/yolo_tutorial にいる状態で始まります
```

イメージには次が入っています:

- C++ ビルド環境 (build-essential / cmake / clang / gdb)
- OpenCV 4.9.0(ソースからビルド, dnn モジュール込み)
  ※ Ubuntu 24.04 標準の OpenCV 4.6 は YOLOv8 の ONNX を dnn で読めないため、
    4.7 以降が必要。詳細は `docker/yolo/Dockerfile` のコメント参照。
- モデルを ONNX に書き出すためだけの Python (ultralytics, CPU 版 torch)

## 補足

- CPU 前提の構成です(macOS では GPU は使いません)。`yolov8n`(最小モデル)
  なら CPU でも画像 1 枚は 1 秒未満で処理できます。
- ビルド生成物 (`build/`)、モデル (`*.onnx`, `*.pt`)、サンプル画像、
  出力 (`result.jpg`, `output.mp4`) は Git 管理から除外しています
  (`.gitignore` 参照)。
