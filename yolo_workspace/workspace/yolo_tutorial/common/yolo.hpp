// common/yolo.hpp
//
// OpenCV の dnn モジュールで YOLOv8 の ONNX モデルを動かすための、
// ヘッダオンリーの小さな検出器。各ステップから #include して使う。
//
// 前処理(レターボックス)→ 推論 → 後処理(座標復元・NMS)→ 描画
// までをまとめてある。学習用にわざと素朴・逐次的に書いている。
#pragma once

#include <opencv2/opencv.hpp>

#include <fstream>
#include <string>
#include <vector>

namespace yolo {

// 1 件の検出結果
struct Detection {
    cv::Rect box;        // 元画像上のバウンディングボックス
    int class_id = -1;   // クラス番号 (0..79)
    float confidence = 0.0f;
};

// クラス名リスト(coco.names)を読み込む
inline std::vector<std::string> load_class_names(const std::string& path) {
    std::vector<std::string> names;
    std::ifstream ifs(path);
    std::string line;
    while (std::getline(ifs, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();  // CRLF 対策
        if (!line.empty()) names.push_back(line);
    }
    return names;
}

class Detector {
public:
    // model_path : yolov8n.onnx へのパス
    // input_size : 学習時の入力解像度(YOLOv8 の既定は 640)
    explicit Detector(const std::string& model_path, int input_size = 640)
        : input_size_(input_size) {
        net_ = cv::dnn::readNetFromONNX(model_path);
        // OpenCV の標準 CPU バックエンドを使う
        net_.setPreferableBackend(cv::dnn::DNN_BACKEND_OPENCV);
        net_.setPreferableTarget(cv::dnn::DNN_TARGET_CPU);
    }

    void set_conf_threshold(float t) { conf_threshold_ = t; }
    void set_nms_threshold(float t) { nms_threshold_ = t; }

    // 1 枚の画像に対して物体検出を行う
    std::vector<Detection> detect(const cv::Mat& image) {
        // --- 前処理: アスペクト比を保ったまま input_size x input_size に収める ---
        const float r = std::min(static_cast<float>(input_size_) / image.cols,
                                 static_cast<float>(input_size_) / image.rows);
        const int new_w = static_cast<int>(std::round(image.cols * r));
        const int new_h = static_cast<int>(std::round(image.rows * r));
        const int pad_x = (input_size_ - new_w) / 2;
        const int pad_y = (input_size_ - new_h) / 2;

        cv::Mat resized;
        cv::resize(image, resized, cv::Size(new_w, new_h));

        // 余白は灰色 (114) で埋める(YOLO の慣習)
        cv::Mat letterboxed(input_size_, input_size_, image.type(),
                            cv::Scalar(114, 114, 114));
        resized.copyTo(letterboxed(cv::Rect(pad_x, pad_y, new_w, new_h)));

        // BGR→RGB, 0..1 正規化, NCHW 化をまとめて行う
        cv::Mat blob = cv::dnn::blobFromImage(
            letterboxed, 1.0 / 255.0, cv::Size(input_size_, input_size_),
            cv::Scalar(), /*swapRB=*/true, /*crop=*/false);

        // --- 推論 ---
        net_.setInput(blob);
        cv::Mat out = net_.forward();  // 形状 [1, 84, 8400] 想定

        // --- 後処理 ---
        // 出力を [8400, 84] の 2 次元へ整える。
        // 84 = 4(cx,cy,w,h) + 80(クラススコア)。YOLOv8 に objectness は無い。
        // エクスポート設定によって [1,84,8400] / [1,8400,84] の両方があり得るので
        // 小さい方の次元をクラス+座標の数(=channels)とみなして向きを吸収する。
        const int d1 = out.size[1];
        const int d2 = out.size[2];
        const int channels = std::min(d1, d2);  // 84
        const int anchors = std::max(d1, d2);   // 8400

        cv::Mat pred(d1, d2, CV_32F, out.ptr<float>());
        if (d1 == channels) {
            // [84, 8400] → [8400, 84] に転置して 1 行 = 1 予測にする
            cv::transpose(pred, pred);
        }
        // ここで pred は [anchors, channels]

        const int num_classes = channels - 4;

        std::vector<cv::Rect> boxes;
        std::vector<float> scores;
        std::vector<int> class_ids;

        for (int i = 0; i < anchors; ++i) {
            const float* row = pred.ptr<float>(i);
            // クラススコアのうち最大のものを探す
            const float* class_scores = row + 4;
            cv::Mat scores_mat(1, num_classes, CV_32F,
                               const_cast<float*>(class_scores));
            cv::Point max_loc;
            double max_score = 0.0;
            cv::minMaxLoc(scores_mat, nullptr, &max_score, nullptr, &max_loc);

            if (max_score < conf_threshold_) continue;

            // レターボックス座標系の中心 (cx,cy) と幅高 (w,h)
            const float cx = row[0];
            const float cy = row[1];
            const float w = row[2];
            const float h = row[3];

            // パディングとスケールを外して元画像の座標へ戻す
            const int left = static_cast<int>((cx - w / 2.0f - pad_x) / r);
            const int top = static_cast<int>((cy - h / 2.0f - pad_y) / r);
            const int width = static_cast<int>(w / r);
            const int height = static_cast<int>(h / r);

            boxes.emplace_back(left, top, width, height);
            scores.push_back(static_cast<float>(max_score));
            class_ids.push_back(max_loc.x);
        }

        // --- NMS(重複した枠を 1 つに絞る)---
        std::vector<int> keep;
        cv::dnn::NMSBoxes(boxes, scores, conf_threshold_, nms_threshold_, keep);

        std::vector<Detection> detections;
        detections.reserve(keep.size());
        for (int idx : keep) {
            detections.push_back({boxes[idx], class_ids[idx], scores[idx]});
        }
        return detections;
    }

private:
    cv::dnn::Net net_;
    int input_size_;
    float conf_threshold_ = 0.25f;
    float nms_threshold_ = 0.45f;
};

// 検出結果を画像に描き込む
inline void draw(cv::Mat& image, const std::vector<Detection>& dets,
                 const std::vector<std::string>& class_names) {
    for (const auto& d : dets) {
        const cv::Scalar color(0, 200, 0);
        cv::rectangle(image, d.box, color, 2);

        std::string name = (d.class_id >= 0 &&
                            d.class_id < static_cast<int>(class_names.size()))
                               ? class_names[d.class_id]
                               : std::to_string(d.class_id);
        char label[128];
        std::snprintf(label, sizeof(label), "%s %.0f%%", name.c_str(),
                      d.confidence * 100.0f);

        int baseline = 0;
        cv::Size ts = cv::getTextSize(label, cv::FONT_HERSHEY_SIMPLEX, 0.5, 1,
                                      &baseline);
        int top = std::max(d.box.y, ts.height + 4);
        cv::rectangle(image, cv::Point(d.box.x, top - ts.height - 4),
                      cv::Point(d.box.x + ts.width, top), color, cv::FILLED);
        cv::putText(image, label, cv::Point(d.box.x, top - 3),
                    cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 255), 1);
    }
}

}  // namespace yolo
