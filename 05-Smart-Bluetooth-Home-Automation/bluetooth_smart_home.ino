// ElectroBuddy (@ElectroBuddyIn)
// Project 05: Smartphone Bluetooth Smart Home Automation (Arduino Uno + HC-05 + 2-Ch Relay)
// Pinout:
//   HC-05: VCC -> 5V | GND -> GND | TXD -> D10 | RXD -> D11 (via 1kΩ / 2kΩ voltage divider to GND)
//   2-Ch 5V Relay (Active-LOW): VCC -> 5V | GND -> GND | IN1 (Light) -> D7 | IN2 (Fan) -> D8
// Bluetooth Commands (9600 baud):
//   '1' = Light ON | '2' = Light OFF
//   '3' = Fan ON   | '4' = Fan OFF
//   'A' = ALL ON   | '0' = ALL OFF

#include <SoftwareSerial.h>

SoftwareSerial bt(10, 11); // RX = D10, TX = D11

const int lightRelay = 7;
const int fanRelay   = 8;

void setup() {
  bt.begin(9600);
  Serial.begin(9600);

  pinMode(lightRelay, OUTPUT);
  pinMode(fanRelay, OUTPUT);

  // Active-LOW Relay: HIGH keeps relays OFF on startup
  digitalWrite(lightRelay, HIGH);
  digitalWrite(fanRelay, HIGH);

  Serial.println("ElectroBuddy Bluetooth Smart Home Ready!");
}

void loop() {
  if (bt.available()) {
    char cmd = bt.read();

    if (cmd == '1') {
      digitalWrite(lightRelay, LOW);
      bt.println("LIGHT: ON");
    } 
    else if (cmd == '2') {
      digitalWrite(lightRelay, HIGH);
      bt.println("LIGHT: OFF");
    } 
    else if (cmd == '3') {
      digitalWrite(fanRelay, LOW);
      bt.println("FAN: ON");
    } 
    else if (cmd == '4') {
      digitalWrite(fanRelay, HIGH);
      bt.println("FAN: OFF");
    } 
    else if (cmd == 'A' || cmd == 'a') {
      digitalWrite(lightRelay, LOW);
      digitalWrite(fanRelay, LOW);
      bt.println("ALL: ON");
    } 
    else if (cmd == '0') {
      digitalWrite(lightRelay, HIGH);
      digitalWrite(fanRelay, HIGH);
      bt.println("ALL: OFF");
    }
  }
}
