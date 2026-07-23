# step01: 環境確認

OpenCV(dnn モジュール込み)が C++ から使えることを確認します。

## ビルドと実行

```bash
cd /workspace/yolo_tutorial/step01_setup
cmake -S . -B build
cmake --build build
./build/check_env
```

## 期待する出力

```
OpenCV バージョン : 4.9.0
dnn モジュール    : 利用可能
...
環境確認 OK。...
```

ここまでエラーなく通れば C++ 側の準備は完了です。
次に `models/` でモデル(ONNX)を用意してから step02 に進みます。
