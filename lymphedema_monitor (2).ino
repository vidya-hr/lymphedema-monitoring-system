/************************************************************
   AI BASED LYMPHEDEMA MONITORING SYSTEM
   ESP32 + FLEX + FSR + HX711 + MPU6050 + LM35 + LCD + BLYNK
 ************************************************************/

#define BLYNK_TEMPLATE_ID "TMPL3vnkvPi8Z"
#define BLYNK_TEMPLATE_NAME "lymphedema monitor"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#include <HX711.h>

#include <Wire.h>
#include <MPU6050.h>

#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

// ---------------- WIFI ----------------

char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// ---------------- SENSOR PINS ----------------

// FLEX SENSOR
#define FLEX_PIN 34

// FSR SENSOR
#define FSR_PIN 35

// LM35
#define TEMP_PIN 32

// HX711
#define DT 4
#define SCK 5

// ---------------- OBJECTS ----------------

HX711 scale;
MPU6050 mpu;
hd44780_I2Cexp lcd;

// ---------------- VARIABLES ----------------

float temperature;
int flexValue;
int fsrValue;
long strainValue;
int motionValue;

String statusText;

// ======================================================

void setup()
{
  Serial.begin(115200);

  // LCD
  lcd.begin(16, 2);
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Connecting...");

  // WIFI + BLYNK
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // HX711
  scale.begin(DT, SCK);

  // I2C
  Wire.begin();

  // MPU6050
  mpu.initialize();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");

  Serial.println("System Ready");

  delay(2000);
}

// ======================================================

void loop()
{
  Blynk.run();

  // ---------------- FLEX ----------------

  flexValue = analogRead(FLEX_PIN);

  // ---------------- FSR ----------------

  fsrValue = analogRead(FSR_PIN);

  // ---------------- TEMPERATURE ----------------

  int tempRaw = analogRead(TEMP_PIN);

  float voltage = tempRaw * (3.3 / 4095.0);

  temperature = voltage * 100.0;

  // ---------------- HX711 ----------------

  strainValue = scale.read();

  // remove negative values
  if (strainValue < 0)
  {
    strainValue = 0;
  }

  // ---------------- MPU6050 ----------------

  int16_t ax, ay, az;

  mpu.getAcceleration(&ax, &ay, &az);

  motionValue = abs(ax) + abs(ay) + abs(az);

  // ======================================================
  // SWELLING DETECTION LOGIC
  // ======================================================

  statusText = "NORMAL";

  if (
    temperature > 37.0 ||
    flexValue > 2500 ||
    fsrValue > 1500 ||
    strainValue > 50000
  )
  {
    statusText = "SWELLING";

    // ALERT LED ON
    Blynk.virtualWrite(V6, 255);
  }
  else
  {
    statusText = "NORMAL";

    // ALERT LED OFF
    Blynk.virtualWrite(V6, 0);
  }

  // ======================================================
  // SERIAL MONITOR
  // ======================================================

  Serial.print("Temp: ");
  Serial.print(temperature);

  Serial.print(" C | Flex: ");
  Serial.print(flexValue);

  Serial.print(" | FSR: ");
  Serial.print(fsrValue);

  Serial.print(" | Strain: ");
  Serial.print(strainValue);

  Serial.print(" | Motion: ");
  Serial.print(motionValue);

  Serial.print(" | Status: ");
  Serial.println(statusText);

  // ======================================================
  // LCD DISPLAY
  // ======================================================

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("T:");
  lcd.print(temperature, 1);

  lcd.print(" ");

  lcd.print(statusText);

  lcd.setCursor(0, 1);

  lcd.print("F:");
  lcd.print(flexValue);

  lcd.print(" P:");
  lcd.print(fsrValue);

  // ======================================================
  // SEND DATA TO BLYNK
  // ======================================================

  Blynk.virtualWrite(V0, temperature);

  Blynk.virtualWrite(V1, flexValue);

  Blynk.virtualWrite(V2, fsrValue);

  Blynk.virtualWrite(V3, strainValue);

  Blynk.virtualWrite(V4, motionValue);

  Blynk.virtualWrite(V5, statusText);

  delay(1000);
}
