"""YOLOv8n を C++(OpenCV DNN)から読める ONNX に書き出す。

推論本体は C++ だが、モデルの用意だけは ultralytics(Python)を一度使うのが
一番手軽なのでこのスクリプトを用意している。コンテナ内で 1 回だけ実行すればよい。

    python export_model.py

実行すると同じディレクトリに yolov8n.onnx が生成される。
"""

from pathlib import Path

from ultralytics import YOLO


def main() -> None:
    here = Path(__file__).resolve().parent

    # 初回は yolov8n.pt(約 6MB)を自動ダウンロード
    model = YOLO("yolov8n.pt")

    # OpenCV 4.6 系でも読めるよう opset=12 で書き出す
    exported = model.export(format="onnx", opset=12, imgsz=640)

    # export() は .pt と同じ場所に onnx を作るので models/ 直下へ移動しておく
    exported_path = Path(exported)
    target = here / "yolov8n.onnx"
    if exported_path.resolve() != target.resolve():
        exported_path.replace(target)

    print(f"\n書き出し完了: {target}")


if __name__ == "__main__":
    main()
