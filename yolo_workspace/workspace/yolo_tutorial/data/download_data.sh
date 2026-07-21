#!/usr/bin/env bash
# サンプル画像をダウンロードする。step02 などの入力に使う。
set -euo pipefail

cd "$(dirname "$0")"

echo "サンプル画像をダウンロードします..."
wget -q -O bus.jpg    https://ultralytics.com/images/bus.jpg
wget -q -O zidane.jpg https://ultralytics.com/images/zidane.jpg

echo "完了:"
ls -1 *.jpg
