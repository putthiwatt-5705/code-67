// ข้อมูลการเชื่อมต่อ Blynk Template (ต้องอยู่บนสุดเสมอ)
#define BLYNK_TEMPLATE_ID "TMPL63QnQX-Qa"
#define BLYNK_TEMPLATE_NAME "Quickstart Template"
#define BLYNK_AUTH_TOKEN "YVozJVPgSDUfrCX61LFQ9qxZWxvQsd9o"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// ตั้งค่าชื่อ Wi-Fi และรหัสผ่าน (กรอกข้อมูล Wi-Fi ของคุณตรงนี้)
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// กำหนดขา Water Sensor
const int SENSOR_POWER_PIN = 25;
const int SENSOR_SIGNAL_PIN = 34;

// กำหนดขา LED 3 สี
const int LED_GREEN = 18;
const int LED_YELLOW = 19;
const int LED_RED = 21;

// ค่า Calibrate (ปรับแก้ตามค่าจริงที่วัดได้)
int minWaterValue = 0;     // ค่าตอนเซ็นเซอร์แห้ง
int maxWaterValue = 2600;  // ค่าตอนจุ่มน้ำถึงขีดสูงสุด

BlynkTimer timer;

// ฟังก์ชันอ่านค่าเซ็นเซอร์และส่งข้อมูลขึ้น Blynk (ทำงานทุก 1 วินาที)
void sendSensorData() {
  // 1. เปิดไฟเลี้ยงและอ่านค่าเซ็นเซอร์
  digitalWrite(SENSOR_POWER_PIN, HIGH);
  delay(10);
  int rawValue = analogRead(SENSOR_SIGNAL_PIN);
  digitalWrite(SENSOR_POWER_PIN, LOW);  // ปิดไฟเลี้ยงเพื่อลดการเกิดสนิม

  // 2. แปลงค่าเป็นเปอร์เซ็นต์ (0 - 100%)
  int waterLevel = map(rawValue, minWaterValue, maxWaterValue, 0, 100);
  waterLevel = constrain(waterLevel, 0, 100);

  // แสดงผลผ่าน Serial Monitor
  Serial.print("Raw Value: ");
  Serial.print(rawValue);
  Serial.print(" | Water Level: ");
  Serial.print(waterLevel);
  Serial.println("%");

  // 3. ควบคุมไฟ LED 3 สี และส่งสถานะไปยัง Blynk (0 = ปิด, 1 = เปิด)
  if (waterLevel < 30) {
    // ระดับน้ำต่ำ (ไฟสีเขียวติด)
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, LOW);

    Blynk.virtualWrite(V0, 0);  // LED แดง ปิด
    Blynk.virtualWrite(V1, 0);  // LED เหลือง ปิด
    Blynk.virtualWrite(V2, 1);  // LED เขียว เปิด
  } else if (waterLevel < 70) {
    // ระดับน้ำปานกลาง (ไฟสีเหลืองติด)
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, HIGH);
    digitalWrite(LED_RED, LOW);

    Blynk.virtualWrite(V0, 0);  // LED แดง ปิด
    Blynk.virtualWrite(V1, 1);  // LED เหลือง เปิด
    Blynk.virtualWrite(V2, 0);  // LED เขียว ปิด
  } else {
    // ระดับน้ำสูง (ไฟสีแดงติด)
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, HIGH);

    Blynk.virtualWrite(V0, 1);  // LED แดง เปิด
    Blynk.virtualWrite(V1, 0);  // LED เหลือง ปิด
    Blynk.virtualWrite(V2, 0);  // LED เขียว ปิด
  }
}

void setup() {
  Serial.begin(115200);

  // ตั้งค่าขา Water Sensor
  pinMode(SENSOR_POWER_PIN, OUTPUT);
  digitalWrite(SENSOR_POWER_PIN, LOW);

  // ตั้งค่าขา LED เป็น OUTPUT
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  // เชื่อมต่อ Wi-Fi และ Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // ตั้งเวลาให้ฟังก์ชัน sendSensorData ทำงานทุกๆ 1000 มิลลิวินาที (1 วินาที)
  timer.setInterval(1000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}