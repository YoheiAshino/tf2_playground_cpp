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