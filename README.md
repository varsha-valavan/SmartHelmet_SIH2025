# Smart Helmet for Two-Wheeler Safety
### Smart India Hackathon 2025

An IoT-based smart helmet system that prevents unsafe riding through real-time monitoring, automatic crash detection, and emergency alerts — all integrated with an Android app via Bluetooth.

---

## Problem Statement

Every year, thousands of two-wheeler accidents result in fatalities due to:
- Riders not wearing helmets
- Drunk driving
- Delayed emergency response after crashes

This smart helmet addresses all three.

---

## Features

| Feature | Sensor | Action |
|---------|--------|--------|
| Helmet Wear Detection | FSR Pressure Sensor | Blocks ignition if helmet not worn |
| Alcohol Detection | MQ-3 Gas Sensor | Blocks ignition + sends BT alert |
| Crash Detection | MPU9250 IMU | Sends GPS location to emergency contact |
| GPS Tracking | Neo-6M GPS | Real-time location in crash alerts |
| Ignition Interlock | Reed Switch | Physically locks bike start |
| Local Alert | Active Buzzer | Audio warning for all events |
| App Integration | HC-05 Bluetooth | Sends all alerts to Android app |

---

## System Architecture

```
SMART HELMET
│
├── SENSORS
│   ├── FSR (Force Sensitive Resistor)
│   │   └── Detects helmet wear/pressure
│   ├── MQ-3 Alcohol Sensor
│   │   └── Detects rider intoxication
│   ├── MPU9250 IMU
│   │   └── Detects crash/fall (accel + gyro)
│   ├── Reed Switch
│   │   └── Detects helmet strap lock status
│   └── Neo-6M GPS
│       └── Tracks real-time location
│
├── PROCESSING UNIT
│   └── Arduino Uno/Nano
│       └── Reads all sensor data & runs logic
│
├── OUTPUT / ALERT DEVICES
│   ├── Buzzer
│   │   └── Local audible alert (immediate warning)
│   └── HC-05 Bluetooth Module
│       └── Sends data to paired smartphone
│
└── ANDROID APP
    ├── Live Alerts
    │   └── Real-time notifications to rider/emergency contact
    ├── Crash Location
    │   └── Sends GPS coordinates on crash detection
    └── Alcohol Warning
        └── Displays intoxication alert, may disable ignition
```

---

## Project Structure

```
SmartHelmet_SIH2025/
│
├── src/
│   ├── smart_helmet.ino          # Main Arduino sketch (final version)
│   └── fsr_calibration_test.ino  # FSR sensor calibration utility
│
├── circuit/
│   └── components_and_wiring.md  # Pin connections + component placement
│
├── docs/
│   └── (demo script, presentation notes)
│
├── libraries.md                  # Required Arduino libraries
├── .gitignore
└── README.md
```

---

## Hardware Required

- Arduino Uno or Nano
- MPU9250 IMU Module
- Neo-6M GPS Module
- HC-05 Bluetooth Module
- MQ-3 Alcohol Gas Sensor
- FSR (Force Sensitive Resistor)
- Reed Switch + small magnet
- Active Buzzer
- Red LED + 220Ω resistor
- 10kΩ resistor (for FSR voltage divider)
- 9V battery / LiPo battery pack

---

## How to Use

### 1. Install Arduino Libraries
See [libraries.md](libraries.md) for required libraries.

### 2. Wire the Components
See [circuit/components_and_wiring.md](circuit/components_and_wiring.md) for full pin connections.

### 3. Calibrate FSR
Upload `src/fsr_calibration_test.ino` first.
Open Serial Monitor (9600 baud) and note the FSR reading when helmet is worn.
Update `PRESSURE_THRESHOLD` in `smart_helmet.ino` accordingly.

### 4. Upload Main Sketch
Upload `src/smart_helmet.ino` to your Arduino.

### 5. Pair Android App
Pair your phone with HC-05 (default PIN: `1234`).
Connect via a Bluetooth terminal app or the custom Android app.
All alerts will appear on the app in real time.

---

## Alert Logic

```
Startup
  │
  ├─► Helmet NOT worn?  → Buzzer ON + BT alert + Ignition BLOCKED
  │
  ├─► Alcohol detected? → LED ON + Buzzer ON + BT alert + Ignition BLOCKED
  │
  └─► Crash detected?   → Buzzer ON + GPS location sent via BT to app
```

---

## Demo Script (SIH Presentation)

1. Show all components individually with name and use case
2. Show the working circuit and explain how it works
3. Show the Android app with live alerts (screen recording)
4. Explain how the circuit integrates with the app via Bluetooth
5. Show the helmet with component positioning and future implementations

---

## Future Enhancements

- SOS SMS via GSM module (SIM800L) without needing a phone
- Cloud dashboard for fleet/family monitoring
- Night visibility LED strip integration
- Fall detection with angle-based algorithms
- Solar charging for helmet battery

---

## Team

Deepika Sri S
Akshaya H
Mohan Babu K
Yatin Krishna G H 
Senthil Kumar Seelan

Smart India Hackathon 2025 Prelims

---

## License

MIT License
