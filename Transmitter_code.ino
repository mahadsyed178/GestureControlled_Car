#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <MPU6050.h>  // Install via Library Manager

MPU6050 mpu;

uint8_t receiverMacAddress[] = {0x40, 0x22, 0xD8, 0xFF, 0x7C, 0x7C};

struct PacketData {
  byte xAxisValue;
  byte yAxisValue;
  byte switchPressed;
};
PacketData data;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

byte mapAccelToByte(int16_t accelValue) {
  // Convert -17000 to 17000 range into 0 to 254
  int mapped = map(accelValue, -17000, 17000, 0, 254);
  mapped = constrain(mapped, 0, 254);
  return (byte)mapped;
}

void setup() {
  Serial.begin(115200);
  Wire.begin();

  mpu.initialize();
  if (!mpu.testConnection()) {
    Serial.println("MPU connection failed");
    while (1);
  }

  Serial.println("MPU connected!");
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    while (1);
  }

  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMacAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    while (1);
  }
}

void loop() {
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  data.xAxisValue = mapAccelToByte(ax);
  data.yAxisValue = mapAccelToByte(ay);
  data.switchPressed = 0;

  esp_err_t result = esp_now_send(receiverMacAddress, (uint8_t *)&data, sizeof(data));

  if (result != ESP_OK) {
    Serial.println("Error sending the data");
  }

  delay(100);
}