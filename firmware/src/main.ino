#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <SPI.h>
#include <MFRC522.h>

// --- PIN DEFINITIONS ---
// I2C LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// RFID
#define RST_PIN 17
#define SS_PIN 5
MFRC522 mfrc522(SS_PIN, RST_PIN);

// Keypad
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {13, 12, 14, 27};
byte colPins[COLS] = {26, 25, 33, 32};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Actuators & Indicators
#define SERVO_PIN 15
#define BUZZER_PIN 4
#define LED_GREEN 2
#define LED_RED 16

// --- SECURITY SETTINGS ---
String correctPIN = "1234";
String inputPIN = "";
String authorizedRFID = "45 28 89 AB"; // Example authorized UID
int failedAttempts = 0;
bool isLocked = true;
bool isAlarmActive = false;

// --- ZERO-LIBRARY SERVO CONFIG (ESP32 v3 Compatible) ---
const int LEDC_FREQ = 50;
const int LEDC_RES = 10;
void setServoAngle(int angle) {
  int duty = map(angle, 0, 180, 26, 123); // 500us to 2400us mapped to 10-bit
  ledcWrite(SERVO_PIN, duty);
}

void setup() {
  Serial.begin(115200);
  
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  
  // Attach Servo
  ledcAttach(SERVO_PIN, LEDC_FREQ, LEDC_RES);
  lockSystem();

  // Init LCD
  lcd.init();
  lcd.backlight();
  
  // Init SPI & RFID
  SPI.begin();
  mfrc522.PCD_Init();
  
  updateDisplay("Locker System", "Scan or Enter PIN");
  sendJSON("status", "System Boot", "LOCKED");
}

void loop() {
  // Check for Remote Serial Commands from Dashboard
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "CMD_UNLOCK") {
      unlockSystem("DASHBOARD");
    } else if (cmd == "CMD_LOCK") {
      lockSystem();
      sendJSON("status", "Remote Locked", "LOCKED");
    } else if (cmd == "CMD_SILENCE") {
      silenceAlarm();
    }
  }

  // If in Alarm state, lock out physical inputs
  if (isAlarmActive) {
    digitalWrite(BUZZER_PIN, !digitalRead(BUZZER_PIN)); // Toggle buzzer for siren effect
    digitalWrite(LED_RED, !digitalRead(LED_RED)); // Flash red LED
    delay(200);
    return;
  }

  // --- 1. Check RFID ---
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    String uidString = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
      uidString += String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
      uidString += String(mfrc522.uid.uidByte[i], HEX);
    }
    uidString.trim();
    uidString.toUpperCase();

    if (uidString == authorizedRFID || uidString == "D3 94 B7 12" || uidString == "A1 B2 C3 D4") { // Allow some generic UIDs for Wokwi
      unlockSystem("RFID: " + uidString);
    } else {
      triggerFailedAttempt("RFID: " + uidString);
    }
    mfrc522.PICC_HaltA();
    delay(1000);
  }

  // --- 2. Check Keypad ---
  char key = keypad.getKey();
  if (key) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(50);
    digitalWrite(BUZZER_PIN, LOW);

    if (key == '#') {
      // Submit PIN
      if (inputPIN == correctPIN) {
        unlockSystem("KEYPAD");
      } else {
        triggerFailedAttempt("KEYPAD: " + inputPIN);
      }
      inputPIN = ""; // reset
    } else if (key == '*') {
      // Clear PIN or manual Lock
      inputPIN = "";
      if (!isLocked) {
        lockSystem();
        sendJSON("status", "Manual Locked", "LOCKED");
      } else {
        updateDisplay("Locker Locked", "PIN Cleared");
        delay(1000);
        updateDisplay("Locker Locked", "Enter PIN:");
      }
    } else {
      // Append to PIN
      if (inputPIN.length() < 4) {
        inputPIN += key;
        String stars = "";
        for (int i=0; i<inputPIN.length(); i++) stars += "*";
        updateDisplay("Enter PIN:", stars);
      }
    }
  }
}

// --- HELPER FUNCTIONS ---

void unlockSystem(String method) {
  isLocked = false;
  failedAttempts = 0; // reset attempts
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, LOW);
  setServoAngle(90); // Unlock position
  
  updateDisplay("Access Granted!", "Welcome.");
  sendJSON("access_granted", "Method: " + method, "UNLOCKED");
  
  delay(3000);
  updateDisplay("Locker OPEN", "Press * to Lock");
}

void lockSystem() {
  isLocked = true;
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED, HIGH);
  setServoAngle(0); // Lock position
  updateDisplay("Locker Locked", "Scan or Enter PIN");
}

void triggerFailedAttempt(String reason) {
  failedAttempts++;
  digitalWrite(LED_RED, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(300);
  digitalWrite(BUZZER_PIN, LOW);
  
  if (failedAttempts >= 3) {
    isAlarmActive = true;
    updateDisplay("ALARM TRIGGERED!", "Unauthorized");
    sendJSON("alarm", "Max Attempts Reached (" + reason + ")", "LOCKED");
  } else {
    updateDisplay("Access Denied!", "Attempts: " + String(failedAttempts) + "/3");
    sendJSON("access_denied", "Invalid: " + reason, "LOCKED");
    delay(2000);
    updateDisplay("Locker Locked", "Scan or Enter PIN");
  }
}

void silenceAlarm() {
  isAlarmActive = false;
  failedAttempts = 0;
  digitalWrite(BUZZER_PIN, LOW);
  lockSystem();
  sendJSON("status", "Alarm Silenced", "LOCKED");
}

void updateDisplay(String line1, String line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void sendJSON(String event, String message, String state) {
  // Simple JSON formatting for the dashboard
  Serial.print("{\"event\":\"");
  Serial.print(event);
  Serial.print("\",\"message\":\"");
  Serial.print(message);
  Serial.print("\",\"state\":\"");
  Serial.print(state);
  Serial.println("\"}");
}
