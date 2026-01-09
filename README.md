# 智慧環境監控系統

## 專案簡介

本專案為一個基於 Arduino 與 ESP32 的智慧環境監控系統，能夠即時監測室內環境的溫度、濕度與二氧化碳濃度，並透過 MQTT 協定將數據傳送至雲端平台進行分析與視覺化。系統整合多種感測器與控制介面，提供完整的環境監控解決方案。

## 專案特色

- **多感測器整合**：整合 DHT11 溫濕度感測器與 DS-CO2-20 二氧化碳感測器
- **雙微控制器架構**：採用 Arduino UNO 與 ESP32 分工協作
- **無線通訊**：透過 WiFi 連接網路，使用 MQTT 協定傳輸數據
- **人機介面**：提供按鈕控制與薄膜鍵盤輸入功能
- **即時監控**：持續監測環境參數並即時上傳至雲端

## 系統架構

```
┌─────────────┐     Serial     ┌─────────────┐     WiFi/MQTT     ┌─────────────┐
│ Arduino UNO │ ──────────────> │   ESP32     │ ────────────────> │ MQTT Broker │
│             │                 │             │                   │             │
│ DS-CO2-20   │                 │ DHT11       │                   │ 雲端平台    │
│ CO2 Sensor  │                 │ 溫濕度感測器│                   │             │
└─────────────┘                 │ 按鈕控制    │                   └─────────────┘
                                │ 鍵盤輸入    │
                                └─────────────┘
```

## 硬體需求

### 主要元件
- **ESP32 開發板** × 1
- **Arduino UNO** × 1
- **DS-CO2-20 二氧化碳感測器** × 1
- **DHT11 溫濕度感測器** × 1
- **薄膜鍵盤（4×4）** × 1
- **按鈕開關** × 2
- **杜邦線、麵包板** 若干

### 連接方式

#### Arduino UNO 連接
- **Pin 10 (RX)**: 連接 DS-CO2-20 的 TX
- **Pin 11 (TX)**: 連接 DS-CO2-20 的 RX
- **Pin 0 (TX)**: 連接 ESP32 的 RX2 (Pin 16)

#### ESP32 連接
- **Pin 19**: DHT11 資料腳位
- **Pin 16 (RX2)**: 接收來自 Arduino UNO 的數據
- **Pin 4**: 窗戶開關按鈕
- **Pin 5**: 空調開關按鈕
- **Pin 12-15**: 鍵盤列腳位
- **Pin 18, 21-23**: 鍵盤行腳位

## 軟體需求

### 開發環境
- **Arduino IDE** (版本 1.8.x 或以上)
- **ESP32 開發板支援** (需安裝 ESP32 開發板套件)

### 所需函式庫
- `WiFi.h` (ESP32 內建)
- `HTTPClient.h` (ESP32 內建)
- `PubSubClient.h` - MQTT 通訊函式庫
- `DHT.h` - DHT11 感測器函式庫
- `Keypad.h` - 薄膜鍵盤函式庫
- `SoftwareSerial.h` (Arduino 內建)

### 安裝函式庫
在 Arduino IDE 中，透過「工具」→「管理程式庫」安裝以下函式庫：
- **PubSubClient** by Nick O'Leary
- **DHT sensor library** by Adafruit
- **Keypad** by Mark Stanley, Alexander Brevig

## 設定說明

### WiFi 設定
在 `ESP32Final.ino` 中修改以下參數：
```cpp
const char* ssid = "your_WiFi_ID";        // 您的 WiFi 名稱
const char* password = "your_WiFi_passward"; // 您的 WiFi 密碼
```

### MQTT 設定
在 `ESP32Final.ino` 中修改以下參數：
```cpp
const char* mqttServer = "your_MQTT Broker_IP"; // MQTT Broker 的 IP 位址
const int mqttPort = 1883;                      // MQTT 端口（預設 1883）
const char* mqttUser = "";                      // MQTT 使用者名稱（若需要）
const char* mqttPassword = "";                  // MQTT 密碼（若需要）
```

## 安裝步驟

1. **安裝開發環境**
   - 下載並安裝 Arduino IDE
   - 在 Arduino IDE 中新增 ESP32 開發板支援：
     - 檔案 → 偏好設定 → 額外的開發板管理員網址
     - 新增：`https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
     - 工具 → 開發板 → 開發板管理員 → 搜尋「ESP32」並安裝

2. **安裝函式庫**
   - 透過 Arduino IDE 的程式庫管理員安裝所需函式庫

3. **上傳程式碼**
   - 將 `ArduinoUNO.ino` 上傳至 Arduino UNO
   - 將 `ESP32Final.ino` 上傳至 ESP32 開發板

4. **連接硬體**
   - 依照上述連接方式完成硬體接線
   - 確認所有連接正確無誤

5. **設定網路**
   - 修改程式碼中的 WiFi 與 MQTT 設定
   - 重新上傳程式碼至 ESP32

## 功能說明

### 感測器功能
- **溫度監測**：透過 DHT11 感測器讀取環境溫度（單位：°C）
- **濕度監測**：透過 DHT11 感測器讀取環境濕度（單位：%）
- **CO2 監測**：透過 DS-CO2-20 感測器讀取二氧化碳濃度（單位：ppm）

### 控制功能
- **窗戶開關**：透過按鈕切換窗戶開關狀態（0: 關閉, 1: 開啟）
- **空調開關**：透過按鈕切換空調開關狀態（0: 關閉, 1: 開啟）
- **人數統計**：透過薄膜鍵盤輸入室內人數（0-4 人）

### 通訊功能
- **WiFi 連接**：自動連接至指定 WiFi 網路
- **MQTT 傳輸**：將感測器數據以 JSON 格式傳送至 MQTT Broker
- **自動重連**：當 WiFi 或 MQTT 連線中斷時自動嘗試重新連接

## 數據格式

系統透過 MQTT 傳送的 JSON 數據格式如下：
```json
{
  "temperature": 25,
  "humidity": 60,
  "CO2": 450,
  "window_open": 1,
  "ac_on": 0,
  "people_count": 2
}
```

**MQTT Topic**: `sensor/data`

## 使用說明

1. **啟動系統**
   - 開啟 Arduino UNO 與 ESP32 的電源
   - 系統會自動連接 WiFi 與 MQTT Broker

2. **監控數據**
   - 開啟 Arduino IDE 的序列監視器（波特率：115200）查看即時數據
   - 或透過 MQTT 訂閱 `sensor/data` 主題接收數據

3. **控制操作**
   - 按下窗戶按鈕切換窗戶狀態
   - 按下空調按鈕切換空調狀態
   - 使用鍵盤輸入數字 0-4 設定室內人數

## 故障排除

### WiFi 連接失敗
- 確認 WiFi 名稱與密碼正確
- 檢查 WiFi 訊號強度
- 確認路由器設定允許新裝置連接

### MQTT 連接失敗
- 確認 MQTT Broker IP 位址正確
- 檢查防火牆設定是否阻擋 MQTT 端口（1883）
- 確認 MQTT Broker 服務正常運行

### 感測器讀取失敗
- 檢查感測器連接是否正確
- 確認感測器供電正常
- 檢查程式碼中的腳位設定是否與實際連接相符

### CO2 數據異常
- 確認 Arduino UNO 與 ESP32 之間的串列通訊正常
- 檢查 DS-CO2-20 感測器連接與供電
- 確認波特率設定一致（9600）

## 專案成果

本專案成功實現了以下目標：
- ✅ 多感測器數據採集與整合
- ✅ 無線網路通訊與雲端數據傳輸
- ✅ 人機介面設計與控制功能
- ✅ 穩定的系統架構與錯誤處理機制

## 未來改進方向

- [ ] 增加更多環境感測器（如 PM2.5、光照強度等）
- [ ] 開發網頁或手機 App 進行數據視覺化
- [ ] 實現自動控制功能（如根據 CO2 濃度自動開啟窗戶）
- [ ] 增加數據儲存功能（如使用 SD 卡或資料庫）
- [ ] 優化電源管理，延長電池供電時間

## 技術文件

### 通訊協定
- **串列通訊**：Arduino UNO 與 ESP32 之間使用 9600 波特率
- **MQTT 協定**：使用 PubSubClient 函式庫實現 MQTT 通訊
- **JSON 格式**：數據以 JSON 格式封裝傳輸

### 感測器規格
- **DHT11**：溫度範圍 0-50°C，濕度範圍 20-90% RH
- **DS-CO2-20**：CO2 測量範圍 0-5000 ppm

## 授權資訊

本專案為畢業專案作品，僅供學術研究與學習使用。

## 作者資訊

- **專案名稱**：智慧環境監控系統
- **開發日期**：2024
- **開發環境**：Arduino IDE, ESP32, Arduino UNO

## 參考資料

- [ESP32 官方文件](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- [Arduino 官方文件](https://www.arduino.cc/reference/en/)
- [MQTT 協定說明](https://mqtt.org/)
- [PubSubClient 函式庫文件](https://github.com/knolleary/pubsubclient)

---

**注意事項**：使用本專案前請確認所有硬體連接正確，並注意用電安全。如有任何問題，請參考故障排除章節或查閱相關技術文件。
