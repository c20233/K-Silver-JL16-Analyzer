#include <Wire.h>

const int SDA_PIN = 5;
const int SCL_PIN = 6;
const int INT_PIN = 7;
const int KEY_PIN = 8;

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("\n--- Super Scanner ---");

  // 内部プルアップを強制有効化
  pinMode(SDA_PIN, INPUT_PULLUP);
  pinMode(SCL_PIN, INPUT_PULLUP);
  
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(10000); // 10kHz (極低速)
}

void scanBus() {
  int nDevices = 0;
  for(uint8_t address = 1; address < 127; address++ ) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found at 0x");
      Serial.println(address, HEX);
      nDevices++;
    }
  }
  if (nDevices == 0) {
    Serial.println("No devices found.");
  }
}

void loop() {
  Serial.println("\n--- Testing with INT = FLOATING (INPUT) ---");
  pinMode(INT_PIN, INPUT);
  delay(100);
  scanBus();
  
  Serial.println("\n--- Testing with INT = HIGH ---");
  pinMode(INT_PIN, OUTPUT);
  digitalWrite(INT_PIN, HIGH);
  delay(100);
  scanBus();
  
  Serial.println("\n--- Testing with INT = LOW ---");
  digitalWrite(INT_PIN, LOW);
  delay(100);
  scanBus();

  Serial.println("\n--- Testing WAKEUP sequence (INT LOW -> HIGH) ---");
  digitalWrite(INT_PIN, LOW);
  delay(20);
  digitalWrite(INT_PIN, HIGH);
  delay(100);
  scanBus();

  delay(3000); // 3秒待ってから最初から繰り返す
}
