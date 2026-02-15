# tf2_playground_cpp

## Overview / 概要

### 日本語
tf2 を使って dynamic transform（動的座標変換）を実行する
最小構成の C++ サンプルコードです。

`odom → base_link` を時間とともに更新し、
ロボットが前進しながら回転している様子を再現します。

### English
A minimal C++ example demonstrating dynamic transforms using tf2.

This node continuously broadcasts a transform from `odom` to `base_link`,
simulating a robot moving forward while rotating.

---

## Purpose / 目的

- tf2 の動的変換の仕組みを理解する
- translation と rotation の両方を扱う
- quaternion による yaw 回転の表現を確認する

---

## What This Node Does

- 10Hz で transform を更新
- x方向に前進
- yaw を増加させて回転
- `odom → base_link` を broadcast

---

## Run

```bash
ros2 run tf2_playground_cpp odom_base_broadcaster
```
## Observe

### 1️⃣ Transform を確認

```bash
ros2 run tf2_ros tf2_echo odom base_link
```
確認ポイント：
- `Translation.x` が時間とともに増加する
- `Rotation.z` と `Rotation.w` が変化する（yaw回転）

---

### 2️⃣ tfツリー確認
```bash
`ros2 run tf2_tools view_frames`
```
生成された `frames.pdf` を確認すると、
odom
└── base_link

のツリー構造が確認できる。

---

## Key Learning / 学習ポイント

- tf2 は transform を「時間付き」で管理している
- dynamic transform は周期的に更新される
- translation（位置）と rotation（姿勢）は独立して扱われる
- yaw 回転は quaternion の `z` と `w` に反映される

---

## Frame Relationship

odom
└── base_link


必要に応じて static transform を追加することで：



map
└── odom
└── base_link


の階層構造を作ることができる。

---

---

## tf2 Listener（Transformの取得側）

### 概要

このノードは、tf2を使用して transform を「取得する側」の実装例です。

以下のクラスを使用しています：

- `tf2_ros::Buffer`
- `tf2_ros::TransformListener`
- `lookupTransform()`

このノードでは、次の transform を取得しています：

map -> base_link


ただし実際に publish されているのは：



map -> odom （static）
odom -> base_link（dynamic）


です。

---

### 重要なポイント

tf2 は内部で transform を自動的に合成します。

map -> odom -> base_link

というチェーンが存在するため、

lookupTransform("map", "base_link", ...)

を呼び出すだけで、合成済みの transform を取得できます。

開発者が手動で transform をつなぐ必要はありません。

---

### 実行時に確認できること

- Translation.x が時間とともに増加する
- yaw回転により quaternion の z と w が変化する
- `TimePointZero` を指定することで「最新の transform」を取得できる

---

### 設計理解

この構成では：

map -> odom -> base_link


という階層構造を持ちます。

- `odom -> base_link` は滑らか（制御向き）
- `map -> base_link` はグローバル整合（ナビ向き）
- SLAMは `map -> odom` を更新する

この分離により、

「滑らかさ」と「正確さ」を両立できる設計になっています。

## Time-aware transforms and extrapolation

tf2 は transform を時間付きで保持するが、履歴は無限ではなく有限（例：~10秒）である。

過去 20 秒の transform を要求すると、バッファにその時刻のデータが存在せず、

`Lookup would require extrapolation into the past`

が発生した。ログには「要求時刻」と「保持している最古の時刻」が表示され、
今回の環境では約10秒分の履歴しか保持していないことが確認できた。

→ tf2 は “座標変換” ではなく “時間付きの transform データベース” であり、
範囲外の時刻は推測（外挿）になるため例外として扱われる。