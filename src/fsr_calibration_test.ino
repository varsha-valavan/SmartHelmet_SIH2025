/*
 * FSR (Force Sensitive Resistor) — Standalone Test Sketch
 * Used to calibrate the PRESSURE_THRESHOLD in smart_helmet.ino
 *
 * Connect FSR to A0.
 * Open Serial Monitor at 9600 baud.
 * Note the reading when helmet is worn vs not worn,
 * then update PRESSURE_THRESHOLD in smart_helmet.ino accordingly.
 */

const int FSR_PIN = A0;

void setup() {
  Serial.begin(9600);
  Serial.println("FSR Calibration Test");
  Serial.println("--------------------");
}

void loop() {
  int fsrValue = analogRead(FSR_PIN);

  Serial.print("FSR Reading: ");
  Serial.print(fsrValue);

  if (fsrValue <= 20) {
    Serial.println("  → Helmet WORN");
  } else {
    Serial.println("  → Helmet NOT worn");
  }

  delay(200);
}
