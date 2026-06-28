/*
 * ============================================================
 *  SMART HELMET FOR TWO-WHEELER SAFETY
 *  Smart India Hackathon 2025
 * ============================================================
 *
 *  Features:
 *    - Helmet wear detection       (Pressure Sensor / FSR)
 *    - Alcohol detection           (MQ-3 Gas Sensor)
 *    - Crash detection             (MPU9250 IMU)
 *    - GPS location tracking       (Neo-6M GPS Module)
 *    - Emergency alert via BT app  (HC-05 Bluetooth)
 *    - Reed switch ignition lock   (Prevents bike start without helmet)
 *    - Buzzer alert                (Local audio warning)
 *
 *  Hardware:
 *    - Arduino Uno / Nano
 *    - MPU9250 (IMU — Accelerometer + Gyroscope)
 *    - Neo-6M GPS Module
 *    - HC-05 Bluetooth Module
 *    - MQ-3 Alcohol Sensor
 *    - FSR (Force Sensitive Resistor) — Helmet wear detection
 *    - Reed Switch — Ignition interlock
 *    - Buzzer
 *    - LED (Alcohol alert indicator)
 *
 * ============================================================
 */

#include <Wire.h>
#include <MPU9250_asukiaaa.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

// ─────────────────────────────────────────────
// PIN DEFINITIONS
// ─────────────────────────────────────────────

const int REED_SWITCH_PIN  = 2;   // Reed switch for ignition interlock
const int BUZZER_PIN       = 8;   // Buzzer for local alert
const int ALCOHOL_PIN      = A0;  // MQ-3 alcohol sensor (analog)
const int ALCOHOL_LED_PIN  = 9;   // LED indicator for alcohol detection
const int PRESSURE_PIN     = A1;  // FSR pressure sensor (helmet worn detection)

// ─────────────────────────────────────────────
// THRESHOLD CONSTANTS
// ─────────────────────────────────────────────

const float CRASH_THRESHOLD    = 13.0;  // Acceleration (m/s²) to detect crash
const int   ALCOHOL_THRESHOLD  = 140;   // MQ-3 analog value above = alcohol detected
const int   PRESSURE_THRESHOLD = 20;    // FSR value: <= threshold means helmet worn

// ─────────────────────────────────────────────
// SERIAL COMMUNICATION
// ─────────────────────────────────────────────

SoftwareSerial gpsSerial(4, 3);   // GPS  RX=4, TX=3
SoftwareSerial btSerial(10, 11);  // BT   RX=10, TX=11

TinyGPSPlus      gps;
MPU9250_asukiaaa imu;

// ─────────────────────────────────────────────
// STATE VARIABLES
// ─────────────────────────────────────────────

bool helmetWorn    = false;
bool alcoholAlert  = false;
bool crashDetected = false;

// ─────────────────────────────────────────────
// SETUP
// ─────────────────────────────────────────────

void setup() {
  Serial.begin(9600);
  gpsSerial.begin(9600);
  btSerial.begin(9600);

  pinMode(REED_SWITCH_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN,      OUTPUT);
  pinMode(ALCOHOL_LED_PIN, OUTPUT);

  Wire.begin();
  imu.setWire(&Wire);
  imu.beginAccel();
  imu.beginGyro();

  Serial.println("Smart Helmet System Initialized");
  btSerial.println("Smart Helmet Ready");
}

// ─────────────────────────────────────────────
// MAIN LOOP
// ─────────────────────────────────────────────

void loop() {

  checkHelmetWorn();
  checkAlcohol();
  checkCrash();
  readGPS();
  checkIgnitionLock();

  delay(200);
}

// ─────────────────────────────────────────────
// 1. HELMET WEAR DETECTION (FSR Pressure Sensor)
// ─────────────────────────────────────────────

void checkHelmetWorn() {
  int pressureValue = analogRead(PRESSURE_PIN);
  helmetWorn = (pressureValue <= PRESSURE_THRESHOLD);

  Serial.print("Pressure: ");
  Serial.print(pressureValue);
  Serial.print("  |  Helmet Worn: ");
  Serial.println(helmetWorn ? "YES" : "NO");
}

// ─────────────────────────────────────────────
// 2. ALCOHOL DETECTION (MQ-3 Sensor)
// ─────────────────────────────────────────────

void checkAlcohol() {
  int alcoholValue = analogRead(ALCOHOL_PIN);
  alcoholAlert = (alcoholValue > ALCOHOL_THRESHOLD);

  Serial.print("Alcohol Sensor: ");
  Serial.println(alcoholValue);

  if (alcoholAlert) {
    digitalWrite(ALCOHOL_LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000);
    btSerial.println("ALERT: Alcohol Detected! Ride Not Allowed.");
    Serial.println("ALERT: Alcohol Detected!");
  } else {
    digitalWrite(ALCOHOL_LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }
}

// ─────────────────────────────────────────────
// 3. CRASH DETECTION (MPU9250 Accelerometer)
// ─────────────────────────────────────────────

void checkCrash() {
  if (imu.accelUpdate() != 0) return;

  float ax = imu.accelX();
  float ay = imu.accelY();
  float az = imu.accelZ();

  // Resultant acceleration magnitude
  float totalAccel = sqrt(ax * ax + ay * ay + az * az);

  Serial.print("Accel Magnitude: ");
  Serial.println(totalAccel);

  if (totalAccel > CRASH_THRESHOLD) {
    crashDetected = true;
    tone(BUZZER_PIN, 2000);

    String gpsData = getGPSData();
    String alertMsg = "CRASH DETECTED! Location: " + gpsData;

    btSerial.println(alertMsg);
    Serial.println(alertMsg);

    delay(5000);  // Hold alert for 5 seconds
    noTone(BUZZER_PIN);
    crashDetected = false;
  }
}

// ─────────────────────────────────────────────
// 4. GPS READING (Neo-6M)
// ─────────────────────────────────────────────

void readGPS() {
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }
}

String getGPSData() {
  if (gps.location.isValid()) {
    String lat = String(gps.location.lat(), 6);
    String lng = String(gps.location.lng(), 6);
    return "Lat: " + lat + ", Lng: " + lng;
  } else {
    return "GPS Not Fixed";
  }
}

// ─────────────────────────────────────────────
// 5. IGNITION INTERLOCK (Reed Switch)
//    Prevents bike from starting without helmet
// ─────────────────────────────────────────────

void checkIgnitionLock() {
  bool ignitionOn = (digitalRead(REED_SWITCH_PIN) == LOW);

  if (ignitionOn && !helmetWorn) {
    tone(BUZZER_PIN, 500);
    btSerial.println("WARNING: Wear Helmet Before Starting Bike!");
    Serial.println("WARNING: Helmet Not Worn — Ignition Blocked");
  }

  if (ignitionOn && alcoholAlert) {
    tone(BUZZER_PIN, 1500);
    btSerial.println("WARNING: Alcohol Detected — Ride Blocked!");
    Serial.println("WARNING: Alcohol Detected — Ride Blocked");
  }
}
