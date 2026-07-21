// step03: 動画に対する物体検出
//
// 動画ファイル(またはカメラ)の各フレームに検出をかけ、
// 枠を描いた動画を output.mp4 として書き出す。
// 1 フレームあたりの推論時間と平均 FPS も表示する。
//
// 使い方:
//   ./build/detect_video <入力動画パス> [モデルパス] [クラス名パス]
//   ./build/detect_video 0   ... カメラ(番号)を入力にする
#include "yolo.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "使い方: " << argv[0]
                  << " <入力動画パス | カメラ番号> [モデルパス] [クラス名パス]\n";
        return 1;
    }
    const std::string source = argv[1];
    const std::string model_path =
        (argc > 2) ? argv[2] : "../models/yolov8n.onnx";
    const std::string names_path =
        (argc > 3) ? argv[3] : "../common/coco.names";

    // 入力を開く。source が数字だけならカメラ番号として扱う
    cv::VideoCapture cap;
    if (source.find_first_not_of("0123456789") == std::string::npos) {
        cap.open(std::stoi(source));
    } else {
        cap.open(source);
    }
    if (!cap.isOpened()) {
        std::cerr << "入力を開けません: " << source << "\n";
        return 1;
    }

    const int width = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    const int height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    double fps = cap.get(cv::CAP_PROP_FPS);
    if (fps <= 0) fps = 30.0;  // カメラ等で取れないことがある

    // 出力動画(mp4)を用意
    cv::VideoWriter writer("output.mp4",
                           cv::VideoWriter::fourcc('m', 'p', '4', 'v'), fps,
                           cv::Size(width, height));
    if (!writer.isOpened()) {
        std::cerr << "出力動画を作成できません\n";
        return 1;
    }

    std::vector<std::string> class_names = yolo::load_class_names(names_path);
    yolo::Detector detector(model_path);
    detector.set_conf_threshold(0.25f);

    cv::Mat frame;
    long frame_count = 0;
    double total_ms = 0.0;

    std::cout << "処理中... (Ctrl+C で中断)\n";
    while (cap.read(frame)) {
        const double t0 = static_cast<double>(cv::getTickCount());
        std::vector<yolo::Detection> dets = detector.detect(frame);
        const double t1 = static_cast<double>(cv::getTickCount());

        const double ms = (t1 - t0) / cv::getTickFrequency() * 1000.0;
        total_ms += ms;
        ++frame_count;

        yolo::draw(frame, dets, class_names);

        // 左上に FPS を表示
        char hud[64];
        std::snprintf(hud, sizeof(hud), "%.1f FPS", 1000.0 / ms);
        cv::putText(frame, hud, cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX,
                    1.0, cv::Scalar(0, 255, 0), 2);

        writer.write(frame);

        if (frame_count % 30 == 0) {
            std::cout << "  " << frame_count << " フレーム処理済み\n";
        }
    }

    if (frame_count > 0) {
        std::cout << "\n完了: " << frame_count << " フレーム\n";
        std::cout << "平均推論時間: " << (total_ms / frame_count) << " ms/フレーム"
                  << "  (約 " << (1000.0 * frame_count / total_ms) << " FPS)\n";
        std::cout << "出力: output.mp4\n";
    }
    return 0;
}
