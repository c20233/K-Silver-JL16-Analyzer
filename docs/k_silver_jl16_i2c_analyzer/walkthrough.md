# K-Silver JL16 I2C Joystick - Analyzer & Visualizer Manual / 解析結果と使い方

[English](#english) | [日本語](#日本語)

---

<h2 id="english">English</h2>

This repository contains programs to analyze the I2C protocol of the K-Silver JL16 capacitive joystick and visualize its output on the Arduino IDE Serial Plotter. These scripts implement software workarounds to establish stable communication even without external I2C pull-up resistors.

### Hardware Connection (e.g., M5AtomS3 Lite)

| JL16 Pin | M5AtomS3 Lite | Function |
| :--- | :--- | :--- |
| **1. GND** | `GND` | Ground |
| **2. SCL** | `G6` | I2C Clock |
| **3. SDA** | `G5` | I2C Data |
| **4. INT** | `G7` | Module Wakeup / Enable pin |
| **5. VDD** | `3V3` | Power (Do NOT use 5V) |
| **6. KEY** | `G8` | Push switch (Physical logic pin) |

> [!WARNING]
> The I2C address of this module is **`0x2E`**. In environments without external pull-up resistors, noise easily disrupts communication. To stabilize the bus, all included programs forcefully enable internal pull-ups and set `Wire.setClock(10000);` (10kHz).

### Program Structure and Usage

All source codes are located in the `src/` folder.

#### 1. `JL16_Visualizer.ino` (Main Program)
The final production code that graphs the joystick movements on the Arduino IDE Serial Plotter.
*   **Usage**:
    1. Flash the program to your board.
    2. Open "Tools" > "Serial Plotter" in the Arduino IDE (Baud rate: 115200).
    3. Moving the joystick will graph the real-time X/Y waves and button state.

#### 2. `I2C_Scanner.ino` (Debug)
A simple scanner to verify if the I2C address (`0x2E`) is correctly recognized on the bus.

#### 3. `Continuous_Analyzer.ino` (Analysis)
An analyzer that streams raw 8-byte data from the JL16 and outputs only when values change. Useful if you want to analyze protocol modifications or other similar joysticks.

---

### Discovered I2C Protocol Details

*   **Communication Method**: No register address is required. By performing a read request (`Wire.requestFrom`) directly to device address `0x2E`, the module streams its internal data starting from the first byte.
*   **Wakeup Procedure**: Before starting communication, the module must be awoken from sleep by pulling the `INT` pin LOW, then HIGH.
*   **Data Format**:
    *   `Data[0]` `Data[1]` : **X-Axis Data** (Big-endian, 13-bit resolution 0-8191. Neutral is ~4096).
    *   `Data[2]` `Data[3]` : **Y-Axis Data** (Big-endian, same as above).
    *   The button state is NOT transmitted via I2C. It must be read independently via the physical `KEY` pin (Active LOW).

---

<h2 id="日本語">日本語</h2>

K-Silver JL16 ジョイスティックのI2Cプロトコルを解析し、Arduino IDEのシリアルプロッタで波形を表示するためのプログラム群です。外部のI2Cプルアップ抵抗を使用せず、ソフトウェアの工夫のみで通信を成立させています。

### ハードウェア接続 (例: M5AtomS3 Lite)

| JL16 ピン | M5AtomS3 Lite | 役割 |
| :--- | :--- | :--- |
| **1. GND** | `GND` | グランド |
| **2. SCL** | `G6` | I2C クロック |
| **3. SDA** | `G5` | I2C データ |
| **4. INT** | `G7` | モジュールのWakeup(起動)ピン |
| **5. VDD** | `3V3` | 電源 (Groveの5Vは使用不可) |
| **6. KEY** | `G8` | プッシュスイッチ (物理ピン) |

> [!WARNING]
> 本モジュールの I2C アドレスは **`0x2E`** です。外部プルアップ抵抗がない環境ではノイズが発生しやすいため、すべてのプログラムで `Wire.setClock(10000);` (10kHz) を設定し、内蔵プルアップを有効にして通信を安定させています。

### プログラムの構成と使い方

すべてのソースコードは `src/` フォルダ内にあります。

#### 1. `JL16_Visualizer.ino` (メインプログラム)
ジョイスティックの動きをArduino IDEの「シリアルプロッタ」でグラフ化する完成版のプログラムです。
*   **使い方**:
    1. プログラムをマイコンに書き込みます。
    2. Arduino IDEの「ツール」>「シリアルプロッタ」を開きます（ボーレート: 115200）。
    3. ジョイスティックを動かすと、X軸・Y軸の波形とボタンのON/OFF状態がリアルタイムで描画されます。

#### 2. `I2C_Scanner.ino` (デバッグ用)
デバイスのI2Cアドレス(`0x2E`)が正しく認識されているか確認するためのスキャナーです。

#### 3. `Continuous_Analyzer.ino` (解析用)
JL16から送られてくる生データ（8バイトストリーム）を読み取り、値が変化した時だけシリアルモニタに出力するアナライザです。プロトコルの仕様変更や、他の類似ジョイスティックを解析したい場合に使用します。

---

### 判明したI2Cプロトコル仕様

*   **通信方式**: レジスタアドレスの指定は不要です。デバイスアドレス `0x2E` に対して読み取り要求（`Wire.requestFrom`）を行うと、内部データが先頭から順に出力される「ストリーム方式」です。
*   **Wakeup手順**: 通信を開始する前に、`INT`ピンをLOWにしてからHIGHに引き上げることで、モジュールがスリープから復帰します。
*   **データフォーマット**:
    *   `Data[0]` `Data[1]` : **X軸データ** (ビッグエンディアン, 0〜8191の13bit解像度。ニュートラルは4096付近)
    *   `Data[2]` `Data[3]` : **Y軸データ** (ビッグエンディアン, 同上)
    *   ボタンはI2C通信には含まれず、独立した物理ピン(`KEY`)のLOW/HIGHで判定します。
