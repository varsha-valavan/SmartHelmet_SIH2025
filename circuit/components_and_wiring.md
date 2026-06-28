# Circuit & Component Reference

## Components Used

| Component | Model | Purpose |
|-----------|-------|---------|
| Microcontroller | Arduino Uno / Nano | Main processing unit |
| IMU | MPU9250 | Crash detection via accelerometer |
| GPS Module | Neo-6M | Real-time location tracking |
| Bluetooth Module | HC-05 | Communication with Android app |
| Alcohol Sensor | MQ-3 | Drunk riding prevention |
| Pressure Sensor | FSR (Force Sensitive Resistor) | Helmet wear detection |
| Reed Switch | Generic | Ignition interlock |
| Buzzer | Active Buzzer | Local audio alert |
| LED | Red LED | Alcohol detection indicator |

---

## Pin Connections

### Arduino → MPU9250 (IMU)
| Arduino | MPU9250 |
|---------|---------|
| 3.3V | VCC |
| GND | GND |
| A4 (SDA) | SDA |
| A5 (SCL) | SCL |

### Arduino → Neo-6M GPS
| Arduino | Neo-6M |
|---------|--------|
| D4 (RX) | TX |
| D3 (TX) | RX |
| 5V | VCC |
| GND | GND |

### Arduino → HC-05 Bluetooth
| Arduino | HC-05 |
|---------|-------|
| D10 (RX) | TX |
| D11 (TX) | RX |
| 5V | VCC |
| GND | GND |

### Arduino → MQ-3 Alcohol Sensor
| Arduino | MQ-3 |
|---------|------|
| A0 | AOUT |
| 5V | VCC |
| GND | GND |

### Arduino → FSR Pressure Sensor
| Arduino | FSR |
|---------|-----|
| A1 | Signal (with 10kΩ pull-down to GND) |
| 5V | One leg of FSR |
| GND | Through 10kΩ resistor |

### Arduino → Other Components
| Arduino | Component |
|---------|-----------|
| D2 | Reed Switch (other leg to GND) |
| D8 | Buzzer (+) |
| D9 | LED anode (through 220Ω resistor) |
| GND | Buzzer (−), LED cathode |

---

## Component Placement in Helmet

```
        [HELMET — TOP VIEW]

    +---------------------------+
    |   [MPU9250]  [GPS Ant.]   |
    |      IMU      (outside)   |
    |                           |
    |   [Arduino Nano]          |
    |   [HC-05 BT Module]       |
    |                           |
    |   [MQ-3] ← near visor    |
    |   [FSR]  ← inner lining  |
    |   [Reed] ← strap buckle  |
    |   [Buzzer] ← ear region  |
    +---------------------------+
```

- **MPU9250** — Top/centre of helmet for best impact detection
- **GPS antenna** — Outer surface for clear sky signal
- **MQ-3** — Near the visor opening to sample rider's breath
- **FSR** — Inner foam lining (top/forehead area) — pressed when worn
- **Reed Switch** — Chin strap buckle (magnet on strap, reed on helmet)
- **Buzzer** — Near ear area for audible alerts
- **Arduino + BT** — Rear cavity of helmet

---

## Libraries Required

Install via Arduino IDE → Tools → Manage Libraries:

```
MPU9250_asukiaaa   by asukiaaa
TinyGPSPlus        by Mikal Hart
```

SoftwareSerial and Wire are built into Arduino IDE.
