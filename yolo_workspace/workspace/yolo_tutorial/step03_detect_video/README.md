# step03: 動画に対する物体検出

step02 の検出処理を動画の各フレームに適用し、枠を描いた `output.mp4` を
書き出します。1 フレームあたりの推論時間と平均 FPS も測定します。

## ビルドと実行

```bash
cd /workspace/yolo_tutorial/step03_detect_video
cmake -S . -B build
cmake --build build

# 動画ファイルを処理
./build/detect_video /path/to/input.mp4

# カメラ(番号)を処理 ※コンテナからカメラが見える場合のみ
./build/detect_video 0
```

## メモ

- 検出処理そのものは step02 と同じ `common/yolo.hpp` を使い回しています。
  「1 枚の検出をループで回せば動画になる」という点がポイントです。
- CPU 推論なので、大きな動画では時間がかかります。まずは短いクリップで
  試すのがおすすめです。
- コンテナ内から Web カメラや GUI 表示は基本的に使えません。
  ファイル入力 → `output.mp4` 出力で結果を確認してください。
- サンプル動画が手元に無い場合は、スマホで撮った短い mp4 などを
  `data/` に置いて指定するのが手軽です。
