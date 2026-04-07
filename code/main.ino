/***************************************************
 * SMART CIRCUIT BREAKER + ENERGY METER (ESP32)
 * Features:
 * - Voltage, Current, Power Monitoring
 * - Blynk IoT Control (Remote ON/OFF)
 * - Overcurrent & Overvoltage Protection
 * - LCD Display + Buzzer Alert
 ***************************************************/

#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "SMART ENERGY METER"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "ACS712.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// WiFi Credentials
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// Pin Definitions
int vPin = 34;
int cPin = 35;
int relayPin = 26;
int buzzerPin = 2;

// Thresholds
float voltageThreshold = 240;
float currentThreshold = 60; // mA

// Sensor Objects
ACS712 ACS(cPin, 3.3, 4095, 185);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Variables
float currentOffset = 0;
bool relayState = false;

BlynkTimer timer;


// Blynk Relay Control
BLYNK_WRITE(V2)
{
  relayState = param.asInt();
  digitalWrite(relayPin, relayState);

  if(relayState == 1)
  {
    digitalWrite(buzzerPin, LOW);
  }
}


// Current Calibration
void calibrateCurrent()
{
  float sum = 0;

  for(int i = 0; i < 300; i++)
  {
    sum += ACS.mA_AC();
    delay(3);
  }

  currentOffset = sum / 300.0;
}


// Read Current
float readCurrent()
{
  float avg = 0;

  for(int i = 0; i < 100; i++)
  {
    avg += ACS.mA_AC();
  }

  float current = abs((avg / 100.0) - currentOffset);

  if(current <= 12) current = 0;

  return current;
}


// Main Sensor Function
void sendData()
{
  long vSum = 0;
  int samples = 1000;

  for(int i = 0; i < samples; i++)
  {
    int v = analogRead(vPin) - 2048;
    vSum += v * v;
  }

  float vRMS = sqrt((float)vSum / samples);
  float voltage = vRMS * (3.3 / 4095.0) * 260;

  if(voltage < 180)
  {
    voltage = 0;
  }

  float current = readCurrent();
  float power = voltage * (current / 1000.0);

  // Serial Output
  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.print(" V  Current: ");
  Serial.print(current);
  Serial.print(" mA  Power: ");
  Serial.print(power);
  Serial.println(" W");

  // Blynk Update
  Blynk.virtualWrite(V0, voltage);
  Blynk.virtualWrite(V1, current);
  Blynk.virtualWrite(V3, power);

  // LCD Display
  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("VOL:");
  lcd.print(voltage,0);
  lcd.print(" CUR:");
  lcd.print(current,0);

  lcd.setCursor(0,1);
  lcd.print("PWR:");
  lcd.print(power,1);
  lcd.print("W");

  // Over Voltage Protection
  if(voltage > voltageThreshold)
  {
    digitalWrite(relayPin, LOW);
    digitalWrite(buzzerPin, HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("OVER VOLTAGE");

    Blynk.virtualWrite(V2, 0);
  }

  // Over Current Protection
  if(current > currentThreshold)
  {
    digitalWrite(relayPin, LOW);
    digitalWrite(buzzerPin, HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("OVER CURRENT");
    lcd.setCursor(0,1);
    lcd.print("CIRCUIT BREAK");

    Blynk.virtualWrite(V2, 0);
  }
}


// Setup
void setup()
{
  Serial.begin(115200);

  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(relayPin, LOW);
  digitalWrite(buzzerPin, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("SMART CIRCUIT");
  lcd.setCursor(0,1);
  lcd.print("BREAKER START");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  delay(2000);

  ACS.autoMidPoint();
  calibrateCurrent();

  timer.setInterval(1000L, sendData);
}


// Loop
void loop()
{
  Blynk.run();
  timer.run();
}