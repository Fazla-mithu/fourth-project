#include <Wire.h>
#include <TinyGPSPlus.h>
#include <LiquidCrystal_I2C.h>
#include <HardwareSerial.h>

// LCD
LiquidCrystal_I2C lcd(0x27,20,4);

// GPS
TinyGPSPlus gps;
HardwareSerial GPS(2);  // UART2 GPS
HardwareSerial GSM(1);  // UART1 GSM

// GSM Pins
#define GSM_RX 19
#define GSM_TX 18

// Ultrasonic Pins
#define TRIG 4
#define ECHO 5

unsigned long startTime;
bool callMade = false;

void setup() {
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("GPS & GSM Init...");

  // GPS Serial
  GPS.begin(9600, SERIAL_8N1, 16,17);
  // GSM Serial
  GSM.begin(115200, SERIAL_8N1, GSM_RX, GSM_TX);

  // Ultrasonic pinmode
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  delay(3000);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("System Ready!");
  startTime = millis();
}

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 25000); // 25ms timeout
  long distance = duration * 0.034 / 2; // convert to cm

  if (distance == 0 || distance > 400) return -1; // out of range
  return distance;
}

void loop() {
  // ---------------- GPS Read ----------------
  while(GPS.available()) {
    gps.encode(GPS.read());
  }

  // ---------------- Display Update ----------------
  // Line 0: Latitude
  lcd.setCursor(0,0);
  lcd.print("Lat:               ");
  lcd.setCursor(5,0);
  if(gps.location.isValid()) lcd.print(gps.location.lat(),6);
  else lcd.print("Searching...");

  // Line 1: Longitude
  lcd.setCursor(0,1);
  lcd.print("Lon:               ");
  lcd.setCursor(5,1);
  if(gps.location.isValid()) lcd.print(gps.location.lng(),6);
  else lcd.print("Searching...");

  // Line 2: Ultrasonic Distance
  long d = getDistance();
  lcd.setCursor(0,2);
  lcd.print("Dist:              ");
  lcd.setCursor(6,2);
  if(d == -1) lcd.print("No Echo");
  else {
    lcd.print(d);
    lcd.print(" cm");
  }

  // Line 3: Satellites + Call status
  lcd.setCursor(0,3);
  lcd.print("Sats: ");
  if(gps.satellites.isValid()) lcd.print(gps.satellites.value());
  else lcd.print("0");

  // ---------------- Call after 1 minute ----------------
  if(!callMade && millis() - startTime >= 60000) {
    GSM.println("ATD+8801619900311;"); // Replace with number
    lcd.setCursor(12,3);
    lcd.print("Calling...");
    callMade = true;
  }

  delay(800);
}