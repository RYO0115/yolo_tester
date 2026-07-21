# step02: 画像に対する物体検出

ONNX モデルを C++ から読み込み、画像 1 枚を検出します。
チュートリアルの中心となるステップです。

## 前提

- `models/` で `yolov8n.onnx` を用意済みであること
- `data/` にサンプル画像があること
  (無ければ `bash ../data/download_data.sh` を実行)

## ビルドと実行

```bash
cd /workspace/yolo_tutorial/step02_detect_image
cmake -S . -B build
cmake --build build

# 既定 (data/bus.jpg, models/yolov8n.onnx) で実行
./build/detect_image

# 画像を指定して実行
./build/detect_image ../data/zidane.jpg
```

実行すると検出結果がコンソールに表示され、枠を描いた `result.jpg` が
カレントディレクトリに保存されます。

## コードのポイント (`common/yolo.hpp`)

1. **前処理(レターボックス)** — アスペクト比を保ったまま 640x640 に収め、
   余白を灰色で埋める。`blobFromImage` で正規化と NCHW 化を行う。
2. **推論** — `net.forward()` で `[1, 84, 8400]` の出力を得る。
   84 = 4(座標) + 80(クラス)。YOLOv8 に objectness は無い。
3. **後処理** — 各予測の最大クラススコアを取り、閾値以上のものを
   元画像の座標へ戻す。最後に NMS で重複枠を除去する。

引数を変えれば自分の画像やモデルでも試せます。
