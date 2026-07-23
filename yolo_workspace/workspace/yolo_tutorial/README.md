# YOLO C++ チュートリアル

C++(OpenCV の dnn モジュール)で YOLOv8 の物体検出を動かすチュートリアルです。
ステップごとにディレクトリを分けてあります。順番に進めてください。

大きく **2 部構成** です。

- **前半 (step01〜03): 借りたモデルで動かす** … まず「物体検出とは何か」を
  既製の YOLOv8(COCO 80 クラス)を使って体験します。
- **後半 (step04〜08): 自分だけの検出器を作る** … 鉱山向けに
  「ダンプ・ショベル・ドリル・落石・亀裂・水たまり」を検出するモデルを、
  データ収集からラベル付け・学習まで一周して作ります。中学生でも進められる
  ように各ステップの README をやさしく書いています。

## ディレクトリ構成

| 場所 | 内容 |
|---|---|
| `common/` | 共通の検出器ヘッダ (`yolo.hpp`)、`coco.names`、`mining.names` |
| `models/` | モデルを ONNX に書き出す準備スクリプト(最初に 1 回実行) |
| `data/` | サンプル画像のダウンロードスクリプト |
| **前半** | **借りたモデルで動かす** |
| `step01_setup/` | OpenCV が C++ から使えるかの環境確認 |
| `step02_detect_image/` | 画像 1 枚の物体検出(中心となるステップ) |
| `step03_detect_video/` | 動画の各フレームに検出を適用 |
| **後半** | **自分だけの検出器を作る(鉱山向け)** |
| `step04_collect_data/` | YouTube 動画からフレームを切り出してデータを集める |
| `step05_annotate/` | 画像に枠でラベルを付ける(アノテーション)の解説 |
| `step06_prepare_dataset/` | YOLO 形式(train/val + `data.yaml`)に整えるスクリプト |
| `step07_train_colab/` | Google Colab の無料 GPU で学習(Colab ノートブック同梱) |
| `step08_use_custom_model/` | 学習したモデルを C++(step02/03)で動かす |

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

### 後半:自分だけの検出器を作る(step04〜08)

鉱山向けの検出器を、データ集めから作ります。各ステップの README を
順に読み進めてください(概要):

```
step04  YouTube 動画から画像を集める        bash collect_frames.sh <URL> 1 名前
step05  画像に枠でラベルを付ける(makesense.ai などブラウザで)
step06  YOLO 形式に整える                   python make_dataset.py
step07  Colab の無料 GPU で学習              train_colab.ipynb を Colab で開く
step08  できた best.onnx を C++ で動かす      step02/03 にモデルとクラス名を渡す
```

検出したいものは `common/mining.names`(既定は 6 クラス)で定義しています。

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
- データ収集用の `yt-dlp` + `ffmpeg`(step04 で動画から画像を切り出す)

## 補足

- CPU 前提の構成です(macOS では GPU は使いません)。`yolov8n`(最小モデル)
  なら CPU でも画像 1 枚は 1 秒未満で処理できます。
- ビルド生成物 (`build/`)、モデル (`*.onnx`, `*.pt`)、サンプル画像、
  出力 (`result.jpg`, `output.mp4`) は Git 管理から除外しています
  (`.gitignore` 参照)。
