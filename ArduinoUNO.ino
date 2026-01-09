#include <SoftwareSerial.h>

SoftwareSerial Serial1(10, 11); // 軟體串口，用於 DS-CO2-20
static unsigned int co2 = 0;
static unsigned int ucRxBuffer[12];

void setup() {
  Serial.begin(9600); // 與 ESP32 通信
  Serial1.begin(9600); // 與 DS-CO2-20 通信
}

void loop() {
  byte request[] = {0x42, 0x4d, 0xe3, 0x00, 0x00, 0x01, 0x72};
  Serial1.write(request, 7); // 發送請求到 DS-CO2-20
  delay(1000); // 延遲 1 秒等待 DS-CO2-20 回應

  if (Serial1.available() >= 12) { // 確保接收到完整數據
    for (int i = 0; i < 12; i++) {
      ucRxBuffer[i] = Serial1.read();
    }

    if (ucRxBuffer[0] == 0x42 && ucRxBuffer[1] == 0x4d) { // 驗證數據
      co2 = ucRxBuffer[4] * 256 + ucRxBuffer[5];
      Serial.println(co2); // 傳送 CO2 數據到 ESP32
    } else {
      Serial.println("數據校驗失敗");
    }
  } else {
    Serial.println("數據不完整");
  }

  delay(2000); // 增加發送資料的間隔
}
