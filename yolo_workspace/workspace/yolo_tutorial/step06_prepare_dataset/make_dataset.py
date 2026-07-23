"""step06: 集めた画像とラベルを、YOLO が学習できるフォルダ構成に整える。

やること:
  1) raw/images(.jpg)と raw/labels(.txt)を train(訓練)と val(検証)に分ける
  2) dataset/ 以下に YOLO 決まりのフォルダを作ってコピーする
  3) 学習の設定ファイル data.yaml を自動生成する

使い方(コンテナ内):
  cd /workspace/yolo_tutorial/step06_prepare_dataset
  python make_dataset.py

  # 検証用(val)に回す割合を変えたいとき(既定 0.2 = 2割)
  python make_dataset.py --val-ratio 0.2
"""

import argparse
import random
import shutil
from pathlib import Path

HERE = Path(__file__).resolve().parent
# クラス名はチュートリアル共通の定義を読む(step05 と同じ順番になる)
NAMES_FILE = HERE.parent / "common" / "mining.names"

# 画像として扱う拡張子
IMG_EXTS = {".jpg", ".jpeg", ".png"}


def load_class_names() -> list[str]:
    names = [
        line.strip()
        for line in NAMES_FILE.read_text(encoding="utf-8").splitlines()
        if line.strip()
    ]
    if not names:
        raise SystemExit(f"クラス名が空です: {NAMES_FILE}")
    return names


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "--raw", default=str(HERE / "raw"),
        help="images/ と labels/ が入った入力フォルダ(既定: ./raw)",
    )
    parser.add_argument(
        "--out", default=str(HERE / "dataset"),
        help="出力フォルダ(既定: ./dataset)",
    )
    parser.add_argument(
        "--val-ratio", type=float, default=0.2,
        help="検証(val)に回す割合(既定: 0.2 = 2割)",
    )
    parser.add_argument(
        "--seed", type=int, default=0, help="分け方の乱数シード(再現用)",
    )
    args = parser.parse_args()

    raw = Path(args.raw)
    out = Path(args.out)
    img_dir = raw / "images"
    lbl_dir = raw / "labels"

    if not img_dir.is_dir():
        raise SystemExit(
            f"画像フォルダが見つかりません: {img_dir}\n"
            "step05 で書き出した jpg を raw/images/ に、txt を raw/labels/ に置いてください。"
        )

    names = load_class_names()

    # 画像を集める
    images = sorted(p for p in img_dir.iterdir() if p.suffix.lower() in IMG_EXTS)
    if not images:
        raise SystemExit(f"画像が1枚もありません: {img_dir}")

    # ラベル(.txt)が有る画像・無い画像を数える(無い=背景として扱う)
    with_label = sum(1 for p in images if (lbl_dir / (p.stem + ".txt")).exists())

    # 訓練用と検証用にランダムに分ける
    random.seed(args.seed)
    shuffled = images[:]
    random.shuffle(shuffled)
    n_val = max(1, int(len(shuffled) * args.val_ratio)) if len(shuffled) > 1 else 0
    val_set = set(shuffled[:n_val])

    # 出力フォルダを作り直す
    if out.exists():
        shutil.rmtree(out)
    for split in ("train", "val"):
        (out / "images" / split).mkdir(parents=True, exist_ok=True)
        (out / "labels" / split).mkdir(parents=True, exist_ok=True)

    # コピー
    for img in images:
        split = "val" if img in val_set else "train"
        shutil.copy2(img, out / "images" / split / img.name)

        label = lbl_dir / (img.stem + ".txt")
        dst_label = out / "labels" / split / (img.stem + ".txt")
        if label.exists():
            shutil.copy2(label, dst_label)
        else:
            # ラベルが無い画像は「背景(写すべき物体なし)」として空ファイルを置く
            dst_label.write_text("", encoding="utf-8")

    # data.yaml を書き出す(Colab の学習で使う設定ファイル)
    yaml_path = out / "data.yaml"
    names_block = "\n".join(f"  {i}: {n}" for i, n in enumerate(names))
    yaml_path.write_text(
        "# YOLO 学習用データセット設定(step06 が自動生成)\n"
        "# path はデータセットのルート。train/val はそこからの相対パス。\n"
        f"path: {out.resolve()}\n"
        "train: images/train\n"
        "val: images/val\n"
        "\n"
        "names:\n"
        f"{names_block}\n",
        encoding="utf-8",
    )

    n_train = len(images) - n_val
    print("データセットを作成しました。")
    print(f"  画像合計   : {len(images)} 枚 (ラベル付き {with_label} / 背景 {len(images) - with_label})")
    print(f"  訓練 train : {n_train} 枚")
    print(f"  検証 val   : {n_val} 枚")
    print(f"  クラス     : {len(names)} 種類 {names}")
    print(f"  設定ファイル: {yaml_path}")
    print("\n→ この dataset/ フォルダを Colab にアップロードして step07 で学習します。")


if __name__ == "__main__":
    main()
