/*
 * ElectroBuddy - Project 07: ESP-NOW Hand-Gesture Robot (TX Glove)
 * Board: ESP32 Dev Module (Zero external libraries: WiFi.h, esp_now.h, Wire.h built-in)
 * GitHub: https://github.com/Nomitasen/ElectroBuddy-Projects
 *
 * Wiring (I2C Bus - 4 Wires):
 * - MPU6050 VCC -> ESP32 3.3V
 * - MPU6050 GND -> ESP32 GND
 * - MPU6050 SCL -> ESP32 GPIO 22
 * - MPU6050 SDA -> ESP32 GPIO 21
 * Power: Compact 5V USB Power Bank into ESP32 Micro-USB
 */

#include <WiFi.h>
#include <esp_now.h>
#include <Wire.h>

// REPLACE THIS with your Receiver ESP32 #2 MAC Address from mac_finder.ino
uint8_t receiverMAC[] = {0x24, 0x6F, 0x28, 0xAB, 0xCD, 0xEF};

const int MPU_ADDR = 0x68;
const float DEADZONE = 25.0;  // ±25 degree deadzone prevents accidental drift

typedef struct {
  char cmd;
} Packet;

Packet txData;
esp_now_peer_info_t peerInfo;

void setup() {
  Serial.begin(115200);

  // Wake up MPU6050 directly over I2C
  Wire.begin(21, 22);
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);  // PWR_MGMT_1 register
  Wire.write(0);     // Wake up sensor
  Wire.endTransmission(true);

  // Initialize ESP-NOW
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed!");
    return;
  }

  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add RX peer!");
    return;
  }

  Serial.println("TX Glove Ready!");
}

void loop() {
  int16_t ax, ay, az;

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);  // Starting register for accelerometer readings
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  ax = Wire.read() << 8 | Wire.read();
  ay = Wire.read() << 8 | Wire.read();
  az = Wire.read() << 8 | Wire.read();

  float pitch = atan2((float)ax, (float)az) * 57.3;
  float roll  = atan2((float)ay, (float)az) * 57.3;

  char direction = 'S';
  if (pitch > DEADZONE)       direction = 'F';
  else if (pitch < -DEADZONE) direction = 'B';
  else if (roll > DEADZONE)   direction = 'R';
  else if (roll < -DEADZONE)  direction = 'L';

  txData.cmd = direction;
  esp_now_send(receiverMAC, (uint8_t*)&txData, sizeof(txData));

  Serial.printf("Pitch: %.1f | Roll: %.1f | CMD: %c\n", pitch, roll, direction);
  delay(50);  // 20 packets per second
}
