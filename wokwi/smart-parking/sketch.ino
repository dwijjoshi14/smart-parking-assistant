#include <LiquidCrystal.h>
#include <Servo.h>
#include <stdio.h>

// Reference wiring for the two bay parking assistant.
// The original pin map and parts list were not available, so these pins are
// the reference layout for this Wokwi build.
const int TRIG1 = 2;
const int ECHO1 = 3;
const int TRIG2 = 4;
const int ECHO2 = 5;
const int LED_G1 = 6;
const int LED_R1 = 7;
const int LED_G2 = 8;
const int LED_R2 = 9;
const int GATE_PIN = 10;

// LCD is in 4 bit mode on the analog header, used as digital pins.
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);
Servo gate;

const int OCCUPIED_CM = 30;
const unsigned long PRINT_MS = 500;
unsigned long lastPrint = 0;

int readCm(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  unsigned long pulseUs = pulseIn(echoPin, HIGH, 30000UL);
  if (pulseUs == 0) return 400;
  return (int)(pulseUs / 58UL);
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);
  pinMode(LED_G1, OUTPUT);
  pinMode(LED_R1, OUTPUT);
  pinMode(LED_G2, OUTPUT);
  pinMode(LED_R2, OUTPUT);
  digitalWrite(LED_G1, LOW);
  digitalWrite(LED_R1, LOW);
  digitalWrite(LED_G2, LOW);
  digitalWrite(LED_R2, LOW);
  lcd.begin(16, 2);
  lcd.clear();
  gate.attach(GATE_PIN);
  gate.write(90);
  delay(200);
}

void loop() {
  int d1 = readCm(TRIG1, ECHO1);
  int d2 = readCm(TRIG2, ECHO2);
  bool occ1 = d1 > 0 && d1 <= OCCUPIED_CM;
  bool occ2 = d2 > 0 && d2 <= OCCUPIED_CM;
  int freeSpaces = 2 - (occ1 ? 1 : 0) - (occ2 ? 1 : 0);

  digitalWrite(LED_G1, occ1 ? LOW : HIGH);
  digitalWrite(LED_R1, occ1 ? HIGH : LOW);
  digitalWrite(LED_G2, occ2 ? LOW : HIGH);
  digitalWrite(LED_R2, occ2 ? HIGH : LOW);

  // Gate is open while at least one bay is free, closed when both are full.
  gate.write(freeSpaces > 0 ? 90 : 0);

  char line1[17];
  char line2[17];
  snprintf(line1, sizeof(line1), "FREE %d / 2", freeSpaces);
  snprintf(line2, sizeof(line2), "B1 %s B2 %s", occ1 ? "OCC " : "FREE", occ2 ? "OCC " : "FREE");
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.print("        ");
  lcd.setCursor(0, 1);
  lcd.print(line2);
  lcd.print("                ");

  if (lastPrint == 0 || millis() - lastPrint >= PRINT_MS) {
    lastPrint = millis();
    Serial.print("bay1=");
    Serial.print(d1);
    Serial.print("cm bay2=");
    Serial.print(d2);
    Serial.print("cm free=");
    Serial.print(freeSpaces);
    Serial.print("/2 gate=");
    Serial.println(freeSpaces > 0 ? "OPEN" : "CLOSED");
  }
  delay(100);
}
