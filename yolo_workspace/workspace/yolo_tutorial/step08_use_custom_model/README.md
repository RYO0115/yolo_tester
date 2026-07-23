# step08: 学習したモデルを C++ で動かす(仕上げ)

step07 で、鉱山データで学習した **`best.onnx`** ができました。
うれしいことに、C++ 側のプログラム(step02・step03)は **作り直し不要**です。
`common/yolo.hpp` はクラス数を自動で読み取るので、6 クラスのモデルでも
そのまま動きます。**モデルとクラス名を差し替えるだけ**で完成です。

## 手順

### 1) モデルを置く

Colab から落とした `best.onnx` を、コンテナから見える場所に置いて、
分かりやすい名前(例 `mining.onnx`)にします。

```bash
# ホスト側で(best.onnx がダウンロードフォルダにある想定)
cp ~/Downloads/best.onnx \
  /Volumes/AMA_WB_SSD_1TB/workspace/cpp_workspace/yolo_tester/yolo_workspace/workspace/yolo_tutorial/models/mining.onnx
```

`workspace/` はコンテナの `/workspace` にマウントされているので、
これでコンテナ内からも `models/mining.onnx` として見えます。

### 2) クラス名は mining.names を使う

学習で使ったクラス名は `common/mining.names`(step04 で定義したもの)です。
COCO 用の `coco.names` ではなく、こちらを渡します。

### 3) 画像で試す(step02 を再利用)

step02 の `detect_image` は
`[画像パス] [モデルパス] [クラス名パス]` を引数で受け取れます。
そこに **自分のモデルとクラス名** を渡すだけです。

```bash
docker compose exec yolo bash          # コンテナに入る(ホスト側)

cd /workspace/yolo_tutorial/step02_detect_image
cmake -S . -B build && cmake --build build

# 自分のモデルで、鉱山の画像を検出する
./build/detect_image \
    /workspace/yolo_tutorial/step06_prepare_dataset/dataset/images/val/xxxxx.jpg \
    ../models/mining.onnx \
    ../common/mining.names
```

`dump_truck 92%` のように、自分で決めたクラス名で結果が出れば成功です。
`result.jpg` に枠が描かれて保存されます。

### 4) 動画で試す(step03 を再利用)

```bash
cd /workspace/yolo_tutorial/step03_detect_video
cmake -S . -B build && cmake --build build

./build/detect_video \
    <鉱山の動画パス> \
    ../models/mining.onnx \
    ../common/mining.names
```

`output.mp4` に、検出枠つきの動画が書き出されます。

## つまづきやすいポイント

- **枠は出るが名前が変**: クラス名ファイルを間違えています。
  `coco.names` ではなく `mining.names` を渡しているか確認。
- **何も検出されない**: 学習不足の可能性。step07 の `mAP` を確認し、
  データを増やす/`epochs` を増やす。閾値を下げて試すのも手
  (`detect_image.cpp` の `set_conf_threshold(0.25f)` を 0.1 に下げる)。
- **落ちる(実行時エラー)**: `opset=12`・`imgsz=640` で書き出したか確認。
  OpenCV は 4.7 以上が必要(このイメージは 4.9.0)。

## おめでとう!

これで「集める → ラベル付け → 整える → 学習 → C++ で動かす」の
一周ができました。あとはデータを足したり、クラスを増やしたりして、
どんどん賢くしていけます。
