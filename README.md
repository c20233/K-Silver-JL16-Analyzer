# K-Silver JL16 I2C Joystick Analyzer & Visualizer

[English](#english) | [日本語](#日本語)

---

<h2 id="english">English</h2>

This project analyzes the I2C communication protocol of the K-Silver JL16 (I2C version) capacitive joystick and visualizes its operation in the Arduino environment.

We have fully reverse-engineered the mysteries of this module (I2C address, Wakeup sequence, stream read format, operation without external pull-ups), which currently lacks official datasheets or documentation online.

### Features

*   **Works without external pull-up resistors**: Implements software hacks (10kHz slow-down and auto-recovery) to stabilize I2C communication using only the weak internal pull-ups of microcontrollers like the M5AtomS3 Lite or XIAO BLE.
*   **High Resolution (13-bit)**: Captures highly accurate 13-bit (0-8191) data for both X and Y axes, discovered through protocol analysis.
*   **Serial Plotter Support**: Run `JL16_Visualizer.ino` to instantly monitor joystick and physical button waveforms using the Arduino IDE's Serial Plotter.

### Directory Structure

*   `src/JL16_Visualizer/`: Main visualization program (Final version).
*   `src/Continuous_Analyzer/`: Protocol analyzer that streams raw I2C data and outputs changes.
*   `src/I2C_Scanner/`: I2C address scanner optimized for environments without external pull-ups.
*   `docs/k_silver_jl16_i2c_analyzer/`: 
    *   `jl16_arduino_spec.md`: Complete guide to the JL16 pinout and protocol specifications (Japanese).
    *   `jl16_ai_coding_skill.md`: AI prompts to generate flawless JL16 code using ChatGPT/Cursor.

### How to Use

1. Open `src/JL16_Visualizer/JL16_Visualizer.ino` in the Arduino IDE.
2. Flash it to your board.
3. Open "Tools" > "Serial Plotter" (Baud rate: 115200).

### Hardware Specs & Wiring

For detailed specifications and microcontroller wiring, please refer to [docs/k_silver_jl16_i2c_analyzer/jl16_arduino_spec.md](docs/k_silver_jl16_i2c_analyzer/jl16_arduino_spec.md).

---

<h2 id="日本語">日本語</h2>

K-Silver製の静電容量式ジョイスティック「JL16 (I2C版)」のI2C通信プロトコルを解析し、Arduino環境でその動作を可視化するためのプロジェクトです。

インターネット上に公式なデータシートや仕様書がほとんど存在しないこのモジュールの謎（I2Cアドレス、Wakeupシーケンス、ストリーム読み出しフォーマット、内蔵プルアップでの動作条件など）を完全に解明しました。

### 特徴

*   **外部プルアップ抵抗なしでも動作可能**: M5AtomS3 Liteなどのマイコンの内蔵プルアップ抵抗のみを使用し、I2C通信を安定させるためのソフトウェアハック（10kHz減速と死活監視）を実装しています。
*   **13ビットの高解像度**: 解析の結果判明した、X/Y軸それぞれ13ビット（0〜8191）の高精度データを取得します。
*   **シリアルプロッタ対応**: `JL16_Visualizer.ino` を使用すれば、Arduino IDEのシリアルプロッタでジョイスティックと物理ボタンの波形を即座に確認できます。

### ディレクトリ構成

*   `src/JL16_Visualizer/`: メインの可視化プログラム（完成版）。
*   `src/Continuous_Analyzer/`: I2C通信の生データをストリームで監視し、変化を出力するプロトコル解析ツール。
*   `src/I2C_Scanner/`: 外部プルアップなし環境に特化したI2Cアドレススキャナー。
*   `docs/k_silver_jl16_i2c_analyzer/`: 
    *   `jl16_arduino_spec.md`: JL16のピンアサインやプロトコル仕様の完全解説。
    *   `jl16_ai_coding_skill.md`: ChatGPT等にJL16のコードを書かせるためのAI用プロンプト集。

### 使い方

1. `src/JL16_Visualizer/JL16_Visualizer.ino` をArduino IDEで開きます。
2. ボードに書き込みます。
3. Arduino IDEの「ツール」>「シリアルプロッタ」を開きます（ボーレート: 115200）。

### 詳細なハードウェア仕様と接続図

JL16の細かい仕様や、マイコンとの接続ピンアサインについては [docs/k_silver_jl16_i2c_analyzer/jl16_arduino_spec.md](docs/k_silver_jl16_i2c_analyzer/jl16_arduino_spec.md) をご参照ください。
