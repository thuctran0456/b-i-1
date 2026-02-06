#include <Arduino.h>
#include "DHT.h"

// Định nghĩa chân kết nối và loại cảm biến
#define DHTPIN 4     // Chân Data của DHT11 nối với chân GPIO4 (D4) của ESP32
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  Serial.println(F("Đang khởi tạo cảm biến DHT11..."));
  dht.begin();
}

void loop() {
  // Chờ vài giây giữa các lần đo
  delay(2000);

  // Đọc độ ẩm
  float h = dht.readHumidity();
  // Đọc nhiệt độ (độ C)
  float t = dht.readTemperature();

  // Kiểm tra xem việc đọc có thành công không
  if (isnan(h) || isnan(t)) {
    Serial.println(F("Lỗi: Không đọc được dữ liệu từ cảm biến!"));
    return;
  }

  Serial.print(F("Độ ẩm: "));
  Serial.print(h);
  Serial.print(F("%  |  Nhiệt độ: "));
  Serial.print(t);
  Serial.println(F("°C"));
}