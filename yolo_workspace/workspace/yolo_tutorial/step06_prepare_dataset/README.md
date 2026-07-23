# step06: データを YOLO の形に整える(盛り付け)

step05 で「画像(.jpg)+ ラベル(.txt)」がそろいました。
でも YOLO は、決まったフォルダの形とルールでデータを渡さないと学習できません。
このステップでは、それを **自動で整える** スクリプトを使います。

## YOLO が欲しがるフォルダの形

YOLO は「訓練用(train)」と「検証用(val)」の2つにデータを分けて使います。

- **train(訓練)**: これを見てモデルが勉強する。テスト前の問題集。
- **val(検証)**: 勉強に使っていない画像で実力チェック。本番前の模試。

分けておかないと、「問題集を丸暗記しただけ(＝新しい画像に弱い)」なのに
「よくできてる!」と勘違いしてしまいます。だから必ず分けます。

できあがる形はこうです(スクリプトが作ります):

```
dataset/
├── images/
│   ├── train/   ← 訓練用の画像
│   └── val/     ← 検証用の画像
├── labels/
│   ├── train/   ← 訓練用のラベル(画像と同じ名前の .txt)
│   └── val/     ← 検証用のラベル
└── data.yaml    ← 「クラス名」「フォルダの場所」を書いた設定ファイル
```

## やってみよう

### 1) 入力を置く

step05 で書き出した画像とラベルを、このフォルダの `raw/` に置きます。

```
step06_prepare_dataset/
└── raw/
    ├── images/   ← jpg を全部ここへ
    └── labels/   ← 同じ名前の txt を全部ここへ
```

```bash
docker compose exec yolo bash        # コンテナに入る(ホスト側)
cd /workspace/yolo_tutorial/step06_prepare_dataset
mkdir -p raw/images raw/labels
# ここで raw/images に jpg、raw/labels に txt をコピーしておく
```

### 2) スクリプトを実行

```bash
python make_dataset.py
# 検証用の割合を変えたいとき(既定は 2 割)
python make_dataset.py --val-ratio 0.2
```

実行すると `dataset/` と `data.yaml` ができ、次のように表示されます:

```
データセットを作成しました。
  画像合計   : 400 枚 (ラベル付き 380 / 背景 20)
  訓練 train : 320 枚
  検証 val   : 80 枚
  クラス     : 6 種類 ['dump_truck', 'excavator', 'drill', 'rockfall', 'crack', 'puddle']
  設定ファイル: .../dataset/data.yaml
```

## data.yaml って何?

学習の「レシピの表紙」です。中身はこれだけ:

```yaml
path: .../dataset       # データの置き場所
train: images/train     # 訓練画像はここ
val: images/val         # 検証画像はここ
names:                  # クラス番号 → 名前(mining.names と同じ順)
  0: dump_truck
  1: excavator
  2: drill
  3: rockfall
  4: crack
  5: puddle
```

Colab ではこの `data.yaml` を指定するだけで、YOLO が中身を読み取ります。

## 「加工(水増し)」は自分でやらなくていい

「データを加工する」と聞くと、画像を回したり明るさを変えたりして枚数を
増やす **水増し(データ拡張 / augmentation)** を思い浮かべるかもしれません。
YOLO(ultralytics)は **学習中に自動でこれをやってくれます**
(左右反転・拡大縮小・モザイク合成など)。だから初心者が手作業でやる必要は
ありません。まずは「きれいなラベル」を用意することに集中しましょう。

## このステップのゴール

- `dataset/`(train・val に分かれた画像とラベル)と `data.yaml` ができている。

この `dataset/` フォルダごと、次の step07 で Colab にアップロードします。
