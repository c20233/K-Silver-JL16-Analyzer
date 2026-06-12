# K-Silver JL16 I2C Joystick Analyzer & Visualizer

K-Silver製の静電容量式ジョイスティック「JL16 (I2C版)」のI2C通信プロトコルを解析し、Arduino環境でその動作を可視化するためのプロジェクトです。

インターネット上に公式なデータシートや仕様書がほとんど存在しないこのモジュールの謎（I2Cアドレス、Wakeupシーケンス、ストリーム読み出しフォーマット、内蔵プルアップでの動作条件など）を完全に解明しました。

## 特徴

*   **外部プルアップ抵抗なしでも動作可能**: M5AtomS3 Liteなどのマイコンの内蔵プルアップ抵抗のみを使用し、I2C通信を安定させるためのソフトウェアハック（10kHz減速と死活監視）を実装しています。
*   **13ビットの高解像度**: 解析の結果判明した、X/Y軸それぞれ13ビット（0〜8191）の高精度データを取得します。
*   **シリアルプロッタ対応**: `JL16_Visualizer.ino` を使用すれば、Arduino IDEのシリアルプロッタでジョイスティックと物理ボタンの波形を即座に確認できます。

## ディレクトリ構成

*   `src/JL16_Visualizer/`: メインの可視化プログラム（完成版）。
*   `src/Continuous_Analyzer/`: I2C通信の生データをストリームで監視し、変化を出力するプロトコル解析ツール。
*   `src/I2C_Scanner/`: 外部プルアップなし環境に特化したI2Cアドレススキャナー。
*   `docs/k_silver_jl16_i2c_analyzer/`: 
    *   `jl16_arduino_spec.md`: JL16のピンアサインやプロトコル仕様の完全解説。
    *   `jl16_ai_coding_skill.md`: ChatGPT等にJL16のコードを書かせるためのAI用プロンプト集。

## 使い方

1. `src/JL16_Visualizer/JL16_Visualizer.ino` をArduino IDEで開きます。
2. ボードに書き込みます。
3. Arduino IDEの「ツール」>「シリアルプロッタ」を開きます（ボーレート: 115200）。

## 詳細なハードウェア仕様と接続図

JL16の細かい仕様や、マイコンとの接続ピンアサインについては [docs/k_silver_jl16_i2c_analyzer/jl16_arduino_spec.md](docs/k_silver_jl16_i2c_analyzer/jl16_arduino_spec.md) をご参照ください。
