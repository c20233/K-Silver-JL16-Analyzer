# K-Silver JL16 I2C Joystick - Arduino Development Specification / 開発仕様書

[English](#english) | [日本語](#日本語)

---

<h2 id="english">English</h2>

This document is an unofficial specification for controlling the "JL16 (I2C version)" capacitive joystick made by K-Silver in the Arduino environment.

### 1. Hardware Specs & Pinout

The JL16 has a 6-pin interface.

| Pin | Name | Function |
| :--- | :--- | :--- |
| 1 | GND | Ground |
| 2 | SCL | I2C Clock |
| 3 | SDA | I2C Data |
| 4 | INT | **[CRITICAL]** Module Wakeup/Enable control pin |
| 5 | VDD | 3.3V Power (Do NOT use 5V) |
| 6 | KEY | Physical push switch (Active LOW) |

### 2. Communication Protocol Specs

*   **Interface**: I2C (Inter-Integrated Circuit)
*   **I2C Slave Address**: `0x2E`
*   **Speed & Pull-up Resistors**:
    *   **With external pull-ups (Recommended)**: If you add 4.7kΩ - 10kΩ resistors to SDA/SCL, you can communicate at the maximum **`400kHz (400000)`**. This ensures ultra-low latency and saves MCU power.
    *   **Without external pull-ups (Compromise)**: If relying solely on the MCU's weak internal pull-ups, you MUST drop the speed to **`10kHz (10000)`** to prevent bus lockups caused by slow signal rise times.
*   **Communication Method**: No register address is needed. The device uses a "Stream Mode" where you directly request data from the device using `Wire.requestFrom`.

### 3. Required Wakeup Sequence

The JL16 starts in a deep sleep state and will not respond to I2C. You must manually wake it up using the `INT` pin before communicating.

**[Wakeup Steps]**
1. Initialize the I2C bus (`Wire.begin()`) so SDA/SCL are in an idle HIGH state.
2. Set `INT` pin to `OUTPUT`, write `LOW`, and wait 100ms.
3. Write `HIGH` to `INT` and wait 100ms (This rising edge wakes the module).
4. Perform a dummy full-bus I2C scan to generate clock edges and fully awaken the internal I2C engine.

### 4. Data Format

Request 8 continuous bytes from the JL16 via I2C.

| Byte | Content | Notes |
| :--- | :--- | :--- |
| `Data[0]` | X-Axis (High Byte) | Big Endian |
| `Data[1]` | X-Axis (Low Byte)  | Big Endian |
| `Data[2]` | Y-Axis (High Byte) | Big Endian |
| `Data[3]` | Y-Axis (Low Byte)  | Big Endian |
| `Data[4]` ~ `Data[7]` | (Checksum/Reserved) | Safely ignore for standard joystick control |

*   **Resolution**: 13-bit (Range: `0` to `8191`)
*   **Neutral Value**: Around `4096` (`0x1000`)

**C++ Data Assembly Example:**
```cpp
uint16_t x_val = (data[0] << 8) | data[1];
uint16_t y_val = (data[2] << 8) | data[3];
```

### 5. Error Recovery (Keep-Alive)

Due to noise or weak pull-ups, the JL16 might occasionally drop off the bus or return to sleep.
If `Wire.requestFrom` fails, or `Wire.endTransmission()` returns non-zero, immediately execute a "bus clear" to recover:

```cpp
// If no response, force a bus reset/wakeup via a full address scan dummy clocking
for(uint8_t addr = 1; addr < 127; addr++) {
  Wire.beginTransmission(addr);
  Wire.endTransmission();
}
```

---

<h2 id="日本語">日本語</h2>

本ドキュメントは、K-Silver製の静電容量式ジョイスティック「JL16 (I2C版)」をArduino環境で制御するための非公式仕様書です。

### 1. ハードウェア仕様とピンアサイン

JL16は6ピンのインターフェースを持ちます。

| ピン番号 | 名称 | 役割 |
| :--- | :--- | :--- |
| 1 | GND | グランド |
| 2 | SCL | I2C クロック |
| 3 | SDA | I2C データ |
| 4 | INT | **[重要]** モジュールの起動（Wakeup/Enable）制御ピン |
| 5 | VDD | 3.3V 電源 (5Vは不可) |
| 6 | KEY | 物理プッシュスイッチ (LOWアクティブ) |

### 2. 通信プロトコル仕様

*   **インターフェース**: I2C (Inter-Integrated Circuit)
*   **I2Cスレーブアドレス**: `0x2E`
*   **通信速度とプルアップ抵抗の相関関係**: 
    *   **外部プルアップ抵抗あり（推奨）**: 4.7kΩ〜10kΩの外部抵抗をSDA・SCLに追加した場合、I2C規格の最高速である **`400kHz (400000)`** での通信が可能です。通信が一瞬で完了するため、低遅延かつマイコンの省電力化（バッテリー駆動時間の延長）に大きく貢献します。
    *   **外部プルアップ抵抗なし（妥協案）**: マイコンの内蔵プルアップ（弱い抵抗）に頼る場合は、信号のなまりによる通信エラーを防ぐため、通信速度を **`10kHz (10000)`** まで極端に低下させる必要があります。
*   **通信方式**: レジスタアドレスの指定は不要です。デバイスに対して直接データの読み取り要求（`Wire.requestFrom`）を行う「ストリーム方式」を採用しています。

### 3. 必須の起動（Wakeup）シーケンス

JL16は電源を入れただけではI2C通信に応答しません（スリープ状態）。通信を開始する前に、マイコン側から `INT` ピンを操作してモジュールを叩き起こす必要があります。

**【起動手順】**
1. I2Cバス(`Wire.begin()`)を初期化し、SDA/SCLをアイドル状態(HIGH)にする。
2. `INT`ピンを `OUTPUT` に設定し、`LOW` を出力して100ms待機。
3. `INT`ピンに `HIGH` を出力して100ms待機（この立ち上がりエッジでJL16が起動します）。
4. 確実にスリープから起こすため、I2Cバスにダミークロック（全アドレススキャンなど）を送信することを推奨。

### 4. データフォーマット

JL16からI2C経由で8バイトのデータを連続して読み取ります。

| バイト | 内容 | 備考 |
| :--- | :--- | :--- |
| `Data[0]` | X軸データ (上位バイト) | ビッグエンディアン |
| `Data[1]` | X軸データ (下位バイト) | ビッグエンディアン |
| `Data[2]` | Y軸データ (上位バイト) | ビッグエンディアン |
| `Data[3]` | Y軸データ (下位バイト) | ビッグエンディアン |
| `Data[4]` ~ `Data[7]` | (予約またはチェックサム等) | 通常のジョイスティック制御では無視して構いません |

*   **解像度**: 13ビット (値の範囲: `0` 〜 `8191`)
*   **ニュートラル値**: `4096` 付近 (`0x1000`)

**データの組み立て例 (C++)**
```cpp
uint16_t x_val = (data[0] << 8) | data[1];
uint16_t y_val = (data[2] << 8) | data[3];
```

### 5. エラーリカバリ（死活監視）

I2Cバスのノイズやプルアップ不足により、通信中にJL16がスリープに戻ったり、バスがロックしたりすることがあります。
`Wire.requestFrom` が失敗した場合や、`Wire.endTransmission()` が `0` 以外を返した場合は、以下のような「バスリセット処理」を実行して強制復帰させてください。

```cpp
// 応答がない場合は、ダミーの全アドレススキャンでI2Cバスにクロックを流し、モジュールを再起動させる
for(uint8_t addr = 1; addr < 127; addr++) {
  Wire.beginTransmission(addr);
  Wire.endTransmission();
}
```
