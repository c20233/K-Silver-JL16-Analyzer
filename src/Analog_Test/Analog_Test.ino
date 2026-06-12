const int PIN_SDA_X = 5; // 元SDAピン (G5)
const int PIN_SCL_Y = 6; // 元SCLピン (G6)
const int PIN_INT = 7;   // 元INTピン (G7)
const int KEY_PIN = 8;   // KEYピン (G8)

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  // ADCの解像度を設定 (ESP32-S3はデフォルト12bit: 0〜4095)
  analogReadResolution(12);
  
  pinMode(KEY_PIN, INPUT_PULLUP);
  pinMode(PIN_INT, INPUT); // アナログ値も確認してみる
  
  Serial.println("Analog Test Started.");
  Serial.println("X_Analog, Y_Analog, INT_Analog, Button");
}

void loop() {
  // アナログ値として読み取る
  int x_val = analogRead(PIN_SDA_X);
  int y_val = analogRead(PIN_SCL_Y);
  int int_val = analogRead(PIN_INT);
  
  // ボタン状態 (LOW=押されている -> グラフで見やすくするため4000にする)
  int button_val = (digitalRead(KEY_PIN) == LOW) ? 4000 : 0;
  
  // シリアルプロッタ用に出力
  Serial.print(x_val);
  Serial.print(",");
  Serial.print(y_val);
  Serial.print(",");
  Serial.print(int_val);
  Serial.print(",");
  Serial.println(button_val);
  
  delay(50); // 50ms間隔
}
