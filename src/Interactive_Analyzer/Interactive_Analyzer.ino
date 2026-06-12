#include <Wire.h>

const int SDA_PIN = 5;
const int SCL_PIN = 6;
const int INT_PIN = 7;
const int KEY_PIN = 8;

uint8_t target_address = 0x00;
uint8_t baseline_regs[256];
uint8_t current_regs[256];

int stage = 0;

void setup() {
  Serial.begin(115200);
  delay(1000); 
  
  pinMode(KEY_PIN, INPUT_PULLUP);
  
  // 外部プルアップなし対策 (Countermeasure for no external pull-ups)
  pinMode(SDA_PIN, INPUT_PULLUP);
  pinMode(SCL_PIN, INPUT_PULLUP);
  
  // 1. まずI2Cバスを初期化して、SDA/SCLをHIGH（アイドル状態）にする
  // 1. First, initialize the I2C bus and set SDA/SCL to HIGH (idle state)
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(10000); // 10kHz
  
  // 2. モジュールを確実に起動させるためのWakeupシーケンス
  // 2. Wakeup sequence to ensure module startup
  pinMode(INT_PIN, OUTPUT);
  digitalWrite(INT_PIN, LOW);
  delay(100);
  digitalWrite(INT_PIN, HIGH);
  delay(100); 

  // スリープから強制的に目覚めさせるための「ダミースキャン（連続クロック送信）」
  // "Dummy scan (continuous clock transmission)" to force wake from sleep
  Serial.println("I2Cバスに連続クロックを送信してモジュールを完全に起こします... (Sending continuous clocks to I2C bus to wake the module up completely...)");
  for (int i = 0; i < 3; i++) {
    for(uint8_t addr = 1; addr < 127; addr++ ) {
      Wire.beginTransmission(addr);
      Wire.endTransmission();
    }
  }

  // 応答確認（高速に連続リトライしてスリープに戻るのを防ぐ）
  // Check for response (retry rapidly to prevent returning to sleep)
  bool deviceReady = false;
  Serial.println("デバイス(0x2E)への接続を確認中... (Checking connection to device (0x2E)...)");
  for (int retry = 0; retry < 50; retry++) {
    Wire.beginTransmission(target_address);
    if (Wire.endTransmission() == 0) {
      deviceReady = true;
      break;
    }
    delay(10); // 10ms間隔で高速に叩く (Hit rapidly at 10ms intervals)
  }
  Serial.println();
  
  if (!deviceReady) {
    Serial.println("Warning: デバイス(0x2E)からの応答が安定しません。強制的に0x2Eとして続行します。 (Warning: Response from device (0x2E) is unstable. Proceeding as 0x2E forcibly.)");
  } else {
    Serial.println("-> デバイス(0x2E)の安定した応答を確認しました！ (Confirmed stable response from device (0x2E)!)");
  }
  
  Serial.print("Target I2C Device set to 0x");
  Serial.println(target_address, HEX);
  
  Serial.println("\n【ステップ 1】 (Step 1)");
  Serial.println("ジョイスティックから手を離してニュートラル状態にしてください。 (Release the joystick to neutral position.)");
  Serial.println("準備ができたら、シリアルモニタから適当な文字（Enter等）を送信してください。 (Send any character from the serial monitor when ready.)");
}

void readAllRegisters(uint8_t* buffer) {
  // 0x00から0xFFまでのレジスタを読み取り試行 (Attempt to read registers from 0x00 to 0xFF)
  for (int i = 0; i < 256; i++) {
    Wire.beginTransmission(target_address);
    Wire.write((uint8_t)i);
    if (Wire.endTransmission(false) != 0) {
      buffer[i] = 0; // 通信エラー (Communication error)
      continue;
    }
    
    Wire.requestFrom(target_address, (uint8_t)1);
    if (Wire.available()) {
      buffer[i] = Wire.read();
    } else {
      buffer[i] = 0;
    }
  }
}

void compareAndPrint(const char* label) {
  Serial.print("--- ");
  Serial.print(label);
  Serial.println(" 変化レジスタ --- (Changed registers)");
  bool changed = false;
  for (int i = 0; i < 256; i++) {
    // ノイズで1〜2程度変動する可能性も考慮し、より大きな変化（たとえば >3）でフィルタすることも可能ですが、
    // ここでは厳密な差分をすべて出力します。
    // Considering possible noise fluctuations of 1-2, it's possible to filter with larger changes (e.g., >3),
    // but here we output all exact differences.
    if (baseline_regs[i] != current_regs[i]) {
      int diff = abs((int)baseline_regs[i] - (int)current_regs[i]);
      if (diff > 2) { // 微小なノイズ変動を無視（必要に応じて調整）(Ignore minor noise fluctuations; adjust as needed)
        Serial.print("Reg 0x");
        if (i < 16) Serial.print("0");
        Serial.print(i, HEX);
        Serial.print(" : 0x");
        if (baseline_regs[i] < 16) Serial.print("0");
        Serial.print(baseline_regs[i], HEX);
        Serial.print(" -> 0x");
        if (current_regs[i] < 16) Serial.print("0");
        Serial.println(current_regs[i], HEX);
        changed = true;
      }
    }
  }
  if (!changed) {
    Serial.println("有意に変化したI2Cレジスタはありませんでした。 (No significant I2C register changes.)");
  }
  
  // デジタルピンの状態 (Status of digital pins)
  Serial.print("KEY Pin (G8) State: ");
  Serial.println(digitalRead(KEY_PIN) == HIGH ? "HIGH" : "LOW");
  Serial.print("INT Pin (G7) State: ");
  Serial.println(digitalRead(INT_PIN) == HIGH ? "HIGH" : "LOW");
  Serial.println();
}

void loop() {
  if (Serial.available() > 0) {
    // 受信バッファをクリア (Clear receive buffer)
    while(Serial.available() > 0) {
      Serial.read();
      delay(2);
    }
    
    if (stage == 0) {
      Serial.println("ベースライン（ニュートラル状態）を読み込んでいます... (Reading baseline (neutral state)...)");
      readAllRegisters(baseline_regs);
      Serial.println("読み込み完了！ (Read complete!)");
      
      stage = 1;
      Serial.println("\n【ステップ 2】 (Step 2)");
      Serial.println("X軸を右に最大まで倒した状態で保持してください。 (Hold the X-axis fully to the right.)");
      Serial.println("準備ができたら、文字を送信してください。 (Send a character when ready.)");
    }
    else if (stage == 1) {
      Serial.println("X軸最大状態を読み込んでいます...");
      readAllRegisters(current_regs);
      compareAndPrint("X軸右");
      
      stage = 2;
      Serial.println("\n【ステップ 3】");
      Serial.println("Y軸を上に最大まで倒した状態で保持してください。");
      Serial.println("準備ができたら、文字を送信してください。");
    }
    else if (stage == 2) {
      Serial.println("Y軸最大状態を読み込んでいます...");
      readAllRegisters(current_regs);
      compareAndPrint("Y軸上");
      
      stage = 3;
      Serial.println("\n【ステップ 4】");
      Serial.println("プッシュスイッチを押し込んだ状態で保持してください。");
      Serial.println("準備ができたら、文字を送信してください。");
    }
    else if (stage == 3) {
      Serial.println("プッシュスイッチ押し込み状態を読み込んでいます...");
      readAllRegisters(current_regs);
      compareAndPrint("プッシュスイッチ");
      
      stage = 4;
      Serial.println("\n【解析完了】");
      Serial.println("以上の結果をもとに、どのレジスタが各軸に対応しているか特定してください。");
      Serial.println("（16bitデータの場合、通常は隣接する2つのレジスタが大きく変動します）");
      Serial.println("もう一度最初から行う場合は、リセットボタンを押してください。");
    }
  }
}
