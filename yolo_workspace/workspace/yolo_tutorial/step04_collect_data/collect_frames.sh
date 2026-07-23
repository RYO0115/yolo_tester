#!/usr/bin/env bash
# step04: YouTube などの動画から画像(フレーム)を切り出す。
#
# 使い方:
#   bash collect_frames.sh <動画URL> [1秒あたりの枚数] [保存先の名前]
#
# 例:
#   bash collect_frames.sh "https://youtu.be/xxxx" 1 dump01
#     → raw_images/dump01_000001.jpg, dump01_000002.jpg, ... が作られる
#
# 仕組み:
#   1) yt-dlp で動画を一時ファイルにダウンロード
#   2) ffmpeg で「1秒あたり N 枚」の割合でフレームを画像として書き出す
set -euo pipefail
cd "$(dirname "$0")"

URL="${1:-}"
FPS="${2:-1}"            # 1 秒あたり何枚切り出すか(0.5 なら 2 秒に 1 枚)
NAME="${3:-clip}"       # 出力ファイル名の先頭につく名前

if [ -z "$URL" ]; then
    echo "使い方: bash collect_frames.sh <動画URL> [1秒あたりの枚数] [保存先の名前]"
    echo "例:    bash collect_frames.sh 'https://youtu.be/xxxx' 1 dump01"
    exit 1
fi

OUT_DIR="raw_images"
mkdir -p "$OUT_DIR"

TMP_VIDEO="$(mktemp --suffix=.mp4)"
trap 'rm -f "$TMP_VIDEO"' EXIT

echo "[1/2] 動画をダウンロード中..."
# なるべく普通の mp4(720p 程度まで)を1ファイルで取得する
yt-dlp -f "bestvideo[height<=720][ext=mp4]+bestaudio[ext=m4a]/best[height<=720][ext=mp4]/best" \
       --merge-output-format mp4 \
       -o "$TMP_VIDEO" "$URL"

echo "[2/2] フレームを切り出し中 (1秒あたり ${FPS} 枚)..."
# fps=$FPS の割合で JPG を書き出す。連番は 6 桁。
ffmpeg -hide_banner -loglevel error -i "$TMP_VIDEO" \
       -vf "fps=${FPS}" -q:v 2 \
       "${OUT_DIR}/${NAME}_%06d.jpg"

COUNT=$(ls -1 "${OUT_DIR}/${NAME}_"*.jpg 2>/dev/null | wc -l | tr -d ' ')
echo ""
echo "完了: ${OUT_DIR}/ に ${NAME}_*.jpg を ${COUNT} 枚作りました。"
echo "→ 次は step05 でこれらにラベルを付けます。"
