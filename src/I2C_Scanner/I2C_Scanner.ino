#include <Wire.h>

const int SDA_PIN = 5; // M5AtomS3 Lite G5
const int SCL_PIN = 6; // M5AtomS3 Lite G6

void setup() {
  Serial.begin(115200);
  
  // シリアルモニタが開くまで少し待つ（ESP32-S3のUSB CDC用）
  // Wait a little for the serial monitor to open (for ESP32-S3 USB CDC)
  delay(2000); 
  
  Serial.println("\n--- I2C Scanner for M5AtomS3 Lite ---");
  Serial.print("SDA Pin: G"); Serial.println(SDA_PIN);
  Serial.print("SCL Pin: G"); Serial.println(SCL_PIN);
  
  // 外部プルアップ抵抗がないため、内蔵プルアップを明示的に有効化
  // (Force enable internal pull-ups to stabilize operation without external resistors)
  pinMode(SDA_PIN, INPUT_PULLUP);
  pinMode(SCL_PIN, INPUT_PULLUP);
  
  // I2Cの初期化
  // Initialize I2C
  Wire.begin(SDA_PIN, SCL_PIN);
  
  // 弱い内蔵プルアップでも信号が立ち上がるように、クロック速度を極端に遅くする（10kHz）
  // (Set I2C clock extremely low (10kHz) to counter slow rise times)
  Wire.setClock(10000);
  
  Serial.println("Setup completed.");
}

void loop() {
  byte error, address;
  int nDevices;

  // INTピンを利用したモジュールのWakeupシーケンス
  // (Module wakeup sequence using the INT pin)
  // LOW -> HIGH の立ち上がりエッジでデバイスをI2Cバス上で起床させる
  // (Wake up the device on the I2C bus via a LOW -> HIGH rising edge)
  pinMode(INT_PIN, OUTPUT);
  digitalWrite(INT_PIN, LOW);
  delay(100);
  digitalWrite(INT_PIN, HIGH);
  delay(100);

  Serial.println("Scanning I2C bus...");

  nDevices = 0;
  // I2Cアドレス 1 から 126 までをスキャン
  // (Scan I2C addresses from 1 to 126)
  for(address = 1; address < 127; address++ ) {
    // アドレスに対してダミーの書き込みを行い、ACKが返るか確認
    // Perform a dummy write to the address and check if ACK is returned
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("-> I2C device found at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.print(address, HEX);
      Serial.println(" !");
      nDevices++;
    }
    else if (error == 4) {
      Serial.print("-> Unknown error at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
    }    
  }
  
  if (nDevices == 0) {
    Serial.println("No I2C devices found\n");
  } else {
    Serial.println("Scan done.\n");
  }

  // 5秒ごとに再スキャン
  delay(5000);
}
