#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Pin Definitions (Matches ElectroBuddy Wiring)
#define SS_PIN    10   // RC522 SDA
#define RST_PIN   9    // RC522 RST
#define SERVO_PIN 3    // SG90 Servo Signal
#define GREEN_LED 4    // Green LED (+ via 220 ohm)
#define RED_LED   5    // Red LED (+ via 220 ohm)
#define BUZZER    6    // Active Buzzer (+)

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Try 0x3F if LCD stays blank
Servo doorServo;

// Replace with YOUR card's UID from File -> Examples -> MFRC522 -> DumpInfo
String myUID = "A3 4F 21 9C";

void showReady() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SCAN YOUR CARD");
  lcd.setCursor(0, 1);
  lcd.print("DOOR LOCKED");
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  lcd.init();
  lcd.backlight();

  doorServo.attach(SERVO_PIN);
  doorServo.write(0); // Locked position

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  showReady();
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String scannedUID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) scannedUID += "0";
    scannedUID += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) scannedUID += " ";
  }
  scannedUID.toUpperCase();
  Serial.println("Scanned UID: " + scannedUID);

  if (scannedUID == myUID) {
    unlockDoor();
  } else {
    denyAccess();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  showReady();
}

void unlockDoor() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACCESS GRANTED");
  lcd.setCursor(0, 1);
  lcd.print("DOOR UNLOCKED!");

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(BUZZER, HIGH);
  delay(150);
  digitalWrite(BUZZER, LOW);

  doorServo.write(90); // Unlock door
  delay(3000);         // Keep open for 3 seconds
  doorServo.write(0);  // Auto-lock again
  digitalWrite(GREEN_LED, LOW);
}

void denyAccess() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACCESS DENIED!");
  lcd.setCursor(0, 1);
  lcd.print("WRONG CARD!");

  digitalWrite(RED_LED, HIGH);
  digitalWrite(BUZZER, HIGH);
  delay(1500);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
}
