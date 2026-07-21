// step02: 画像に対する物体検出
//
// ONNX モデルを読み込み、1 枚の画像から物体を検出して、
// 結果をコンソールに表示しつつ result.jpg として保存する。
//
// 使い方:
//   ./build/detect_image [画像パス] [モデルパス] [クラス名パス]
// 省略時は data/bus.jpg / models/yolov8n.onnx / common/coco.names を使う。
#include "yolo.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
    const std::string image_path =
        (argc > 1) ? argv[1] : "../data/bus.jpg";
    const std::string model_path =
        (argc > 2) ? argv[2] : "../models/yolov8n.onnx";
    const std::string names_path =
        (argc > 3) ? argv[3] : "../common/coco.names";

    // 入力画像を読み込む
    cv::Mat image = cv::imread(image_path);
    if (image.empty()) {
        std::cerr << "画像を読み込めません: " << image_path << "\n";
        return 1;
    }

    // クラス名と検出器を用意
    std::vector<std::string> class_names = yolo::load_class_names(names_path);
    if (class_names.empty()) {
        std::cerr << "クラス名を読み込めません: " << names_path << "\n";
        return 1;
    }

    yolo::Detector detector(model_path);
    detector.set_conf_threshold(0.25f);

    // 推論
    std::vector<yolo::Detection> dets = detector.detect(image);

    // 結果を表示
    std::cout << "検出数: " << dets.size() << "\n";
    for (const auto& d : dets) {
        std::string name = class_names[d.class_id];
        std::cout << "  - " << name << " (" << static_cast<int>(d.confidence * 100)
                  << "%)  box=[" << d.box.x << ", " << d.box.y << ", "
                  << d.box.width << ", " << d.box.height << "]\n";
    }

    // 結果を描画して保存
    yolo::draw(image, dets, class_names);
    const std::string out_path = "result.jpg";
    cv::imwrite(out_path, image);
    std::cout << "\n結果画像を保存しました: " << out_path << "\n";

    return 0;
}
