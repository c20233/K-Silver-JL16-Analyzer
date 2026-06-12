#include <Wire.h>

const int SDA_PIN = 5;
const int SCL_PIN = 6;
const int INT_PIN = 7;
const int KEY_PIN = 8;
const uint8_t TARGET_ADDR = 0x2E;

uint8_t prev_data[8];
bool first_read = true;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- Continuous Analyzer ---");

  pinMode(KEY_PIN, INPUT_PULLUP);
  
  // 外部プルアップなし対策 (Countermeasure for no external pull-ups)
  pinMode(SDA_PIN, INPUT_PULLUP);
  pinMode(SCL_PIN, INPUT_PULLUP);
  
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(10000); // 10kHz
  
  // モジュールを確実に起動させるためのWakeupシーケンス（一度LOWに落としてからHIGHにする） (Wakeup sequence to ensure module startup: pull LOW then HIGH)
  pinMode(INT_PIN, OUTPUT);
  digitalWrite(INT_PIN, LOW);
  delay(100);
  digitalWrite(INT_PIN, HIGH);
  delay(100);
  
  Serial.println("デバイス(0x2E)を検索しています... (Searching for device 0x2E...)");
}

void loop() {
  // デバイスの存在確認 (Check for device existence)
  Wire.beginTransmission(TARGET_ADDR);
  if (Wire.endTransmission() != 0) {
    // 0x2Eがいない場合は、起きるまで適当なアドレスをスキャンしてバスを刺激する (If 0x2E is not present, scan arbitrary addresses to stimulate the bus until it wakes up)
    Serial.print("."); // 検索中であることを示すドットを表示 (Display dot to indicate searching)
    for(uint8_t addr = 1; addr < 127; addr++) {
      Wire.beginTransmission(addr);
      Wire.endTransmission();
    }
    delay(500);
    return; // 次のループへ (Return to next loop)
  }
  
    if (first_read) {
  // レジスタアドレスを指定せず、直接8バイトを連続で読み取る
  uint8_t current_data[8] = {0};
  uint8_t bytesRead = Wire.requestFrom(TARGET_ADDR, (uint8_t)8);
  
  if (bytesRead > 0) {
    for (int i = 0; i < bytesRead; i++) {
      current_data[i] = Wire.read();
    }
  } else {
    // 読み取り失敗時
    delay(50);
    return;
  }

  // 最初の読み込みならベースラインとして記録して終わる
  if (first_read) {
    memcpy(prev_data, current_data, 8);
    first_read = false;
    Serial.println("ベースラインを取得しました。ジョイスティックを大きく動かしてください！");
    return;
  }

  // 変化があった場合だけ出力する
  bool changed = false;
  for (int i = 0; i < bytesRead; i++) {
    // ノイズ（0x0F, 0x1F, 0xFFなど）は無視
    if (current_data[i] != prev_data[i] && current_data[i] != 0x0F && current_data[i] != 0x1F && current_data[i] != 0xFF) {
      changed = true;
      break;
    }
  }
  
  if (changed) {
    Serial.print("Data: ");
    for (int i = 0; i < bytesRead; i++) {
      if (current_data[i] < 0x10) Serial.print("0");
      Serial.print(current_data[i], HEX);
      Serial.print(" ");
      prev_data[i] = current_data[i]; // 状態を更新
    }
    Serial.println();
  }

  delay(50); // 50ms待って次へ
}
