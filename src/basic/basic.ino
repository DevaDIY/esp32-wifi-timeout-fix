#include <WiFi.h>

// ใส่ชื่อ WiFi และรหัสผ่านของคุณ
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 WiFi Connecting Test");

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  // จุดที่มือใหม่มักติด
  // ถ้า WiFi ต่อไม่ติด โค้ดจะวนอยู่ตรงนี้ตลอด
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // ถ้าต่อ WiFi สำเร็จ ถึงจะมาถึงตรงนี้
  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // ถ้า WiFi ต่อไม่ติด โค้ดจะไม่มาถึง loop นี้เลย
  Serial.println("Main loop is running...");
  delay(1000);
}
