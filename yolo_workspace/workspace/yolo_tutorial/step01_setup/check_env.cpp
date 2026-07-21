// step01: 環境確認
//
// OpenCV が正しくビルド・リンクできているか、dnn モジュールが使えるかを確認する。
// このプログラムがビルドできて実行できれば、C++ 側の環境は準備完了。
#include <opencv2/opencv.hpp>

#include <iostream>

int main() {
    std::cout << "==============================================\n";
    std::cout << " YOLO C++ チュートリアル - 環境確認\n";
    std::cout << "==============================================\n";

    std::cout << "OpenCV バージョン : " << CV_VERSION << "\n";

    // dnn モジュールが使えるか、空のネットを作って確認
    cv::dnn::Net net;
    std::cout << "dnn モジュール    : 利用可能\n";

    // 簡単な行列演算が通るかも一応チェック
    cv::Mat m = (cv::Mat_<float>(2, 2) << 1, 2, 3, 4);
    std::cout << "行列演算チェック  : det = " << cv::determinant(m) << "\n";

    std::cout << "\n環境確認 OK。models/ でモデルを用意して step02 に進めます。\n";
    return 0;
}
