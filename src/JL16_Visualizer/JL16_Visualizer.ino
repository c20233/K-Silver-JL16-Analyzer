#include <Wire.h>

const int SDA_PIN = 5;
const int SCL_PIN = 6;
const int INT_PIN = 7;
const int KEY_PIN = 8;
const uint8_t TARGET_ADDR = 0x2E;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  pinMode(KEY_PIN, INPUT_PULLUP);
  
  // 外部プルアップなし対策 (Workaround for no external pull-up resistors)
  pinMode(SDA_PIN, INPUT_PULLUP);
  pinMode(SCL_PIN, INPUT_PULLUP);
  
  // 1. I2Cバスの初期化 (Initialize I2C bus)
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(10000); // 10kHz (極低速で通信を安定させる / Ultra-low speed for stability)
  
  // 2. モジュール起動 (INTピンによるWakeupシーケンス / Wakeup sequence via INT pin)
  pinMode(INT_PIN, OUTPUT);
  digitalWrite(INT_PIN, LOW);
  delay(100);
  digitalWrite(INT_PIN, HIGH);
  delay(100);
  
  // 3. ダミースキャンで確実にスリープから起こす (Dummy scan to force wakeup from sleep)
  for (int i = 0; i < 3; i++) {
    for(uint8_t addr = 1; addr < 127; addr++ ) {
      Wire.beginTransmission(addr);
      Wire.endTransmission();
    }
  }
  
  // シリアルプロッタ用のラベル (Header labels for Serial Plotter)
  Serial.println("X_Axis, Y_Axis, Button_Press");
}

void loop() {
  // デバイスの存在確認（死活監視） / Check if device is alive (Keep-alive monitoring)
  Wire.beginTransmission(TARGET_ADDR);
  if (Wire.endTransmission() != 0) {
    // 応答がない場合は、通信エラーでバスがロックしたかスリープに入ったと見なす
    // (If no response, assume bus lock or sleep mode)
    // アナライザで非常に効果的だった「全アドレススキャン」で強引にバスをリセット・起床させる
    // (Force reset and wake up the bus using a full address scan)
    for(uint8_t addr = 1; addr < 127; addr++) {
      Wire.beginTransmission(addr);
      Wire.endTransmission();
    }
    delay(10); // 少し待って次のループで復帰を期待する (Wait briefly and hope for recovery in the next loop)
    return;
  }

  uint8_t data[8] = {0};
  // レジスタアドレスを指定せず、直接8バイトを要求する（ストリーム方式）
  // (Request 8 bytes directly without specifying a register address - Stream Mode)
  uint8_t bytesRead = Wire.requestFrom(TARGET_ADDR, (uint8_t)8);
  
  if (bytesRead >= 4) {
    for (int i = 0; i < bytesRead; i++) {
      data[i] = Wire.read();
    }
    
    // データの組み立て (ビッグエンディアン) / Assemble data (Big Endian)
    // data[0]: X-Axis High, data[1]: X-Axis Low
    // data[2]: Y-Axis High, data[3]: Y-Axis Low
    uint16_t x_val = (data[0] << 8) | data[1];
    uint16_t y_val = (data[2] << 8) | data[3];
    
    // 物理スイッチの読み取り / Read physical switch
    // グラフで見やすくするため、押された時(LOW)に8000、離した時(HIGH)に0とする
    // (For better plotting, set to 8000 when pressed (LOW), 0 when released (HIGH))
    int button_val = (digitalRead(KEY_PIN) == LOW) ? 8000 : 0;
    
    // バスの浮きによるノイズ（0xFFFF や 0x0F0F）を除外して出力
    // (Filter out floating bus noise like 0xFFFF or 0x0F0F before printing)
    if (x_val != 0x0F0F && x_val != 0xFFFF && x_val != 0) {
      Serial.print(x_val);
      Serial.print(",");
      Serial.print(y_val);
      Serial.print(",");
      Serial.println(button_val);
    }
  }
  
  delay(10); // 100Hzで高速更新し、スリープを極力防ぐ (Fast 100Hz update to prevent sleep)
}
