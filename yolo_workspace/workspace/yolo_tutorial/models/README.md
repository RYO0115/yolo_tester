# models: モデルの準備

C++ の推論ステップを動かす前に、YOLOv8n を ONNX 形式で用意します。
コンテナ内で **一度だけ** 実行してください。

```bash
cd /workspace/yolo_tutorial/models
python export_model.py
```

成功すると `yolov8n.onnx` がこのディレクトリに生成されます。
以降のステップ (step02 以降) はこの `.onnx` を読み込みます。

## 補足

- `export_model.py` は Python(ultralytics)を使いますが、これはモデルを
  ONNX に変換する準備作業だけのためです。推論本体はすべて C++ です。
- `opset=12` で書き出しています。新しめの opset でも動きますが、
  互換性を優先して 12 を指定しています。
  (なお YOLOv8 の ONNX を dnn で読むには OpenCV 4.7 以降が必要です。
   本チュートリアルのイメージは OpenCV 4.9.0 を使っています。)
- 別サイズのモデルを使いたい場合は `export_model.py` の `yolov8n.pt` を
  `yolov8s.pt` などに変えて再実行してください。
