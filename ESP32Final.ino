#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <PubSubClient.h> // 加入 MQTT 所需的 PubSubClient 函式庫
#include <Keypad.h> // 用於薄膜鍵盤

#define DHTPIN 19 // DHT11 資料腳位
#define DHTTYPE DHT11
DHT dht11(DHTPIN, DHTTYPE);

#define RX2_PIN 16 // ESP32 RX2，與 Arduino TX 相連
#define TX2_PIN 17 // ESP32 TX2，通常未使用

const char* ssid = "your_WiFi_ID";
const char* password = "your_WiFi_passward";

const char* mqttServer = "your_MQTT Broker_IP"; // MQTT Broker 的 IP 位址
const int mqttPort = 1883; // 默認的 MQTT 端口
const char* mqttUser = ""; // 若需要認證，這裡填入 MQTT 的使用者名稱
const char* mqttPassword = ""; // 若需要認證，這裡填入 MQTT 的密碼

WiFiClient espClient;
PubSubClient client(espClient); // 建立 MQTT 客戶端物件

int temperature = 0;
int humidity = 0;
unsigned int co2 = 0;
unsigned int lastValidCO2 = 0; // 儲存最後有效的 CO2 數據
int window_open = 0; // 0: 關閉, 1: 開啟
int ac_on = 0; // 0: 關閉, 1: 開啟
int people_count = 0; // 0 至 4

// 按鈕腳位設定
#define BUTTON_WINDOW 4
#define BUTTON_AC 5
unsigned long lastButtonCheck = 0; // 上次按鈕檢查的時間
const unsigned long buttonDebounceDelay = 200; // 按鈕消抖延遲

// 薄膜鍵盤設定
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[ROWS] = {23, 22, 21, 18}; // 連接到鍵盤的行
byte colPins[COLS] = {15, 14, 13, 12}; // 連接到鍵盤的列
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RX2_PIN, TX2_PIN); // 與 Arduino UNO 通信

  pinMode(BUTTON_WINDOW, INPUT_PULLUP);
  pinMode(BUTTON_AC, INPUT_PULLUP);

  dht11.begin();
  connectWiFi();  // 連接 WiFi
  client.setServer(mqttServer, mqttPort); // 設定 MQTT 伺服器位置與端口
}
void loop() {
  // 若 WiFi 斷線，重新連接
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // 嘗試連接 MQTT（若連線失敗，跳過 MQTT 但繼續執行其他部分）
  if (!client.connected()) {
    if (!reconnectMQTT()) {
      Serial.println("MQTT 連線失敗，跳過本次傳送");
    }
  }
  client.loop(); // 保持 MQTT 連線活躍（若已連線）
  // 讀取 DHT11 資料
  Load_DHT11_Data();
  Load_CO2_Data(); // 讀取 CO2 數據
  // 檢查按鈕狀態
  checkButtons();
  // 檢查薄膜鍵盤輸入
  checkKeypad();
  // 列印狀態到 Serial Monitor
  Serial.println("Window Open: " + String(window_open));
  Serial.println("AC On: " + String(ac_on));
  Serial.println("People Count: " + String(people_count));
  // 準備 MQTT 資料
  String payload = "{\"temperature\":" + String(temperature) +
                   ",\"humidity\":" + String(humidity) +
                   ",\"CO2\":" + String(lastValidCO2) +
                   ",\"window_open\":" + String(window_open) +
                   ",\"ac_on\":" + String(ac_on) +
                   ",\"people_count\":" + String(people_count) + "}";


  // 若 MQTT 已連線，傳送資料
  if (client.connected()) {
    if (client.publish("sensor/data", payload.c_str())) {
      Serial.println("資料已傳送至 MQTT Broker");
    } else {
      Serial.println("MQTT 傳送失敗");
    }
  }
  delay(5000); // 減少延遲，保持檢查頻率
}
void checkButtons() {
  unsigned long currentMillis = millis();
  if (currentMillis - lastButtonCheck > buttonDebounceDelay) {
    static int lastWindowState = digitalRead(BUTTON_WINDOW);
    static int lastAcState = digitalRead(BUTTON_AC);
    int windowState = digitalRead(BUTTON_WINDOW);
    if (windowState != lastWindowState) {
      if (windowState == LOW) {
        window_open = !window_open; // 切換狀態
        Serial.println("Window state toggled: " + String(window_open));
      }
      lastWindowState = windowState;
    }
    int acState = digitalRead(BUTTON_AC);
    if (acState != lastAcState) {
      if (acState == LOW) {
        ac_on = !ac_on; // 切換狀態
        Serial.println("AC state toggled: " + String(ac_on));
      }
      lastAcState = acState;
    }
    lastButtonCheck = currentMillis; // 更新按鈕檢查時間
  }
}
void checkKeypad() {
  char key = keypad.getKey();
  if (key) {
    if (key >= '0' && key <= '4') {
      people_count = key - '0'; // 轉換成整數
      Serial.println("People count updated: " + String(people_count));
    }
  }
}
void Load_CO2_Data() {
  if (Serial2.available()) {
    String receivedData = Serial2.readStringUntil('\n'); // 等待換行符結束
    if (receivedData.length() > 0) {
      co2 = receivedData.toInt();
      lastValidCO2 = co2; // 更新最後有效數據
      Serial.println("CO2: " + String(co2)+" ppm");
    } else {
      Serial.println("未接收到有效數據");
    }
  } else {
    Serial.println("未接收到資料，請檢查連接或波特率是否正確");
    Serial.println("建議確認 Arduino 端是否穩定發送以及 ESP32 接收腳位與波特率設置");
  }
}
void Load_DHT11_Data() {
  // 讀取 DHT11 溫度與濕度資料
  temperature = dht11.readTemperature(); // 讀取攝氏溫度
  humidity = dht11.readHumidity(); // 讀取濕度
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("讀取 DHT11 失敗！");
    temperature = 0;
    humidity = 0;
  }
  Serial.printf("溫度: %d °C\n", temperature);
  Serial.printf("濕度: %d %%\n", humidity);
}
void connectWiFi() {
  WiFi.mode(WIFI_OFF);
  delay(1000);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.println("正在連接 WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("已連接到："); Serial.println(ssid);
  Serial.print("IP 地址："); Serial.println(WiFi.localIP());
}
bool reconnectMQTT() {
  Serial.print("正在嘗試連接 MQTT...");
  if (client.connect("ESP32Client", mqttUser, mqttPassword)) {
    Serial.println("MQTT 連線成功");
    return true;
  } else {
    Serial.print("MQTT 連線失敗，錯誤碼：");
    Serial.println(client.state());
    return false;
  }
}
