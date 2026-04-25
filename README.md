# ESP32 WiFi Timeout Fix

ตัวอย่างโค้ดสำหรับมือใหม่ที่เจอปัญหา **ESP32 ต่อ WiFi ไม่ได้**, ค้างที่ `Connecting...`, หรือโปรแกรมไม่เข้าสู่ `loop()` เพราะโค้ดรอ WiFi แบบไม่มี Timeout

Repo นี้ใช้ประกอบบทเรียนฟรีของ DevaDIY:

- คอร์สฟรี: [ESP32 WiFi Timeout Course](https://devadiy.com/courses/free-esp32-wifi-timeout-course/)
- บทความสอน: [ESP32 ต่อ WiFi ไม่ได้ ติด Timeout แก้ยังไง](https://devadiy.com/esp32-wifi-timeout-fix/)

---

## เหมาะสำหรับใคร

Repo นี้เหมาะสำหรับ:

- มือใหม่ที่เริ่มใช้ ESP32 กับ WiFi
- คนที่เจอปัญหา Serial Monitor ขึ้น `Connecting...` แล้วค้าง
- คนที่อยากเข้าใจ `WiFi.begin()`, `WiFi.status()` และ `millis()`
- คนที่ต้องการต่อยอดไปทำโปรเจกต์ IoT เช่น Smart Farm, Data Logging, Telegram, Google Sheets หรือ Dashboard

---

## โครงสร้างไฟล์

```text
esp32-wifi-timeout-fix/
├── README.md
└── src/
    ├── basic/
    │   └── basic.ino
    ├── Timeout/
    │   └── Timeout.ino
    └── Non_Blocking/
        └── Non_Blocking.ino
```

---

## ตัวอย่างที่ 1: basic

ไฟล์:

```text
src/basic/basic.ino
```

ตัวอย่างนี้เป็นโค้ดพื้นฐานสำหรับเชื่อมต่อ WiFi ด้วย ESP32

```cpp
WiFi.begin(ssid, password);

while (WiFi.status() != WL_CONNECTED) {
  delay(500);
  Serial.print(".");
}
```

### จุดประสงค์ของตัวอย่างนี้

ใช้ให้เห็นปัญหาที่มือใหม่เจอบ่อย คือถ้า WiFi ต่อไม่ติด โค้ดจะวนอยู่ใน `while` ตลอด และไม่เข้าสู่ `loop()`

### ข้อควรระวัง

โค้ดลักษณะนี้เหมาะสำหรับการเริ่มเรียนรู้ แต่ไม่เหมาะกับระบบจริง เพราะถ้า WiFi มีปัญหา โปรแกรมส่วนอื่นจะไม่ทำงานต่อ

---

## ตัวอย่างที่ 2: Timeout

ไฟล์:

```text
src/Timeout/Timeout.ino
```

ตัวอย่างนี้เพิ่ม Timeout ให้ ESP32 รอ WiFi แค่ช่วงเวลาที่กำหนด เช่น 10 วินาที

```cpp
const unsigned long wifiTimeout = 10000;
unsigned long startAttemptTime = millis();

while (WiFi.status() != WL_CONNECTED &&
       millis() - startAttemptTime < wifiTimeout) {
  delay(500);
  Serial.print(".");
}
```

### จุดประสงค์ของตัวอย่างนี้

ถ้าต่อ WiFi ได้ จะแสดง IP Address  
ถ้าต่อไม่ได้ภายในเวลาที่กำหนด จะแสดงข้อความ Timeout และให้โปรแกรมทำงานต่อได้

แนวคิดสำคัญคือ:

> ESP32 ไม่ควรหยุดทั้งระบบเพียงเพราะ WiFi ต่อไม่ได้

---

## ตัวอย่างที่ 3: Non Blocking Reconnect

ไฟล์:

```text
src/Non_Blocking/Non_Blocking.ino
```

ตัวอย่างนี้จำลองโครงสร้างงาน IoT ที่ดีขึ้น โดยแยกงานออกเป็น Task ย่อย เช่น:

- `handleWiFi()` สำหรับจัดการ WiFi และ reconnect
- `readSensorTask()` สำหรับจำลองงานอ่าน Sensor
- `relayControlTask()` สำหรับจำลองงานควบคุม Relay

```cpp
void loop() {
  handleWiFi();
  readSensorTask();
  relayControlTask();
}
```

### จุดประสงค์ของตัวอย่างนี้

ถึง WiFi ยังไม่เชื่อมต่อ หรือ WiFi หลุด ระบบอื่น เช่น Sensor และ Relay ก็ยังสามารถทำงานต่อได้

แนวคิดนี้เหมาะกับงานจริง เช่น:

- Smart Farm
- ระบบรดน้ำอัตโนมัติ
- ระบบแจ้งเตือน
- ระบบควบคุม Relay
- งาน IoT ที่ต้องทำงานต่อแม้อินเทอร์เน็ตไม่เสถียร

---

## วิธีใช้งาน

1. เปิด Arduino IDE
2. ติดตั้ง ESP32 Board Package ให้เรียบร้อย
3. เปิดไฟล์ `.ino` ที่ต้องการทดลอง
4. แก้ชื่อ WiFi และรหัสผ่าน

```cpp
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";
```

5. เลือกบอร์ด ESP32 ที่ใช้งาน
6. เลือก Port ให้ถูกต้อง
7. Upload โค้ด
8. เปิด Serial Monitor ที่ Baud Rate `115200`

---

## สิ่งที่ควรเช็กถ้า ESP32 ต่อ WiFi ไม่ได้

- ชื่อ WiFi ถูกต้องหรือไม่
- Password ถูกต้องหรือไม่
- WiFi เป็น 2.4GHz หรือไม่ เพราะ ESP32 ทั่วไปรองรับ 2.4GHz
- สัญญาณ WiFi แรงพอหรือไม่
- เลือกบอร์ดและ Port ใน Arduino IDE ถูกต้องหรือไม่
- Serial Monitor ตั้ง Baud Rate ตรงกับ `Serial.begin(115200)` หรือไม่

---

## แนวคิดสำคัญ

ในงานทดลอง โค้ดที่รอ WiFi แบบไม่มี Timeout อาจดูเข้าใจง่าย

แต่ในงานจริง ระบบ IoT ไม่ควรค้างเพราะ WiFi ต่อไม่ได้

ระบบที่ดีควร:

- มี Timeout
- มีการ Reconnect เป็นช่วงเวลา
- ไม่ใช้ `delay()` ยาวโดยไม่จำเป็น
- แยกงาน Sensor, Relay และ WiFi ออกจากกัน
- ทำงานพื้นฐานต่อได้แม้ไม่มีอินเทอร์เน็ต

> IoT ที่ดี ไม่ใช่ระบบที่ต่อเน็ตได้ตลอดเวลา แต่คือระบบที่เน็ตหลุดแล้วไม่ตาย

---

## เนื้อหาที่เกี่ยวข้อง

- คอร์สฟรี: [ESP32 WiFi Timeout Course](https://devadiy.com/courses/free-esp32-wifi-timeout-course/)
- บทความ: [ESP32 ต่อ WiFi ไม่ได้ ติด Timeout แก้ยังไง](https://devadiy.com/esp32-wifi-timeout-fix/)
- เว็บไซต์ DevaDIY: [https://devadiy.com/](https://devadiy.com/)

---

## License

ตัวอย่างโค้ดนี้จัดทำเพื่อการเรียนรู้ สามารถนำไปทดลอง แก้ไข และต่อยอดในโปรเจกต์ส่วนตัวได้

ถ้านำไปใช้ประกอบบทความ วิดีโอ หรือคอร์ส กรุณาอ้างอิงกลับมายัง DevaDIY

---

## DevaDIY

DevaDIY สอน ESP32, IoT, Arduino IDE และระบบ Smart Farm สำหรับมือใหม่และ Maker ที่ต้องการสร้างโปรเจกต์ใช้งานจริง

เว็บไซต์: [https://devadiy.com/](https://devadiy.com/)
