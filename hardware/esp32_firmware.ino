/*
 * HealthTrack ESP32 Firmware
 * 智能医药物流监测系统 - 硬件端
 * 功能：采集温湿度、GPS、光照数据并通过MQTT上报
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <TinyGPS++.h>
#include <ArduinoJson.h>

// WiFi配置
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// MQTT配置
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* mqtt_topic = "healthtrack/device/data";
const char* device_id = "ESP32_001";

// 传感器引脚
#define DHT_PIN 4
#define DHT_TYPE DHT22
#define LIGHT_PIN 34
#define GPS_RX 16
#define GPS_TX 17

// 告警阈值
#define TEMP_THRESHOLD 30.0
#define HUMIDITY_THRESHOLD 80.0

DHT dht(DHT_PIN, DHT_TYPE);
TinyGPSPlus gps;
HardwareSerial gpsSerial(1);
WiFiClient espClient;
PubSubClient mqtt(espClient);

void setup() {
  Serial.begin(115200);
  dht.begin();
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  connectWiFi();
  mqtt.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!mqtt.connected()) {
    reconnectMQTT();
  }
  mqtt.loop();

  // 每30秒采集并上报数据
  static unsigned long lastReport = 0;
  if (millis() - lastReport > 30000) {
    collectAndPublish();
    lastReport = millis();
  }

  // 读取GPS数据
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }
}

void connectWiFi() {
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
}

void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT...");
    if (mqtt.connect(device_id)) {
      Serial.println("connected");
    } else {
      delay(5000);
    }
  }
}

void collectAndPublish() {
  // 读取传感器数据
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int light = analogRead(LIGHT_PIN);

  // 检查数据有效性
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor");
    return;
  }

  // 构建JSON数据
  StaticJsonDocument<256> doc;
  doc["device_id"] = device_id;
  doc["timestamp"] = millis() / 1000;
  doc["temperature"] = temperature;
  doc["humidity"] = humidity;
  doc["light"] = light;

  // GPS数据
  if (gps.location.isValid()) {
    JsonObject gpsObj = doc.createNestedObject("gps");
    gpsObj["lat"] = gps.location.lat();
    gpsObj["lng"] = gps.location.lng();
  }

  // 告警检测
  if (temperature > TEMP_THRESHOLD) {
    doc["alert"] = "HIGH_TEMPERATURE";
  }

  // 发布数据
  char buffer[256];
  serializeJson(doc, buffer);
  mqtt.publish(mqtt_topic, buffer);

  Serial.println(buffer);
}
