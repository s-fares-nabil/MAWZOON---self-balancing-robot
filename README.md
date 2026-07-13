# MAWZON — Self-Balancing Robot

<div align="center">
  <img src="images/robot%20image.png" alt="MAWZON Robot" width="400"/>
</div>

A two-wheeled **self-balancing robot** built on an embedded system. Uses an IMU sensor for tilt detection and a PID control loop to keep the robot upright in real time.

---

## Features

- Real-time tilt sensing via MPU6050 (accelerometer + gyroscope)
- PID-based balance control loop
- Dual motor drive with PWM speed regulation
- Optional Bluetooth / wireless control interface
- Modular code structure — easy to tune gains and add features

---

## Hardware Requirements

| Component | Description |
|-----------|-------------|
| Microcontroller | Arduino Nano / ESP32 / ATmega328P |
| IMU Sensor | MPU6050 (6-axis gyroscope + accelerometer) |
| Motors | 2x DC geared motors with encoders |
| Motor Driver | L298N or TB6612FNG |
| Power Supply | 7.4V Li-Po or 6×AA battery pack |
| Chassis | 2-wheel robot base |
| Optional | HC-05 Bluetooth module, OLED display |

---

## Wiring Diagram

<div align="center">
  <img src="images/wiring%20diagram.png" alt="Wiring Diagram" width="600"/>
</div>

| MPU6050 | Arduino |
|---------|---------|
| VCC     | 5V      |
| GND     | GND     |
| SCL     | A5      |
| SDA     | A4      |

| Motor Driver | Arduino |
|--------------|---------|
| ENA / ENB    | D9 / D10 (PWM) |
| IN1–IN4      | D4–D7   |
| VCC          | 5V      |
| GND          | GND     |

---

## Software Requirements

- **Arduino IDE** (≥ 1.8.x) or **PlatformIO**
- Libraries:
  - `Wire.h` — I²C communication
  - `MPU6050.h` — IMU data reading
  - `PID_v1.h` — PID controller

---

## Getting Started

```bash
git clone https://github.com/s-fares-nabil/MAWZON---self-balancing-robot.git
```

1. Open the sketch in Arduino IDE / PlatformIO.
2. Install the required libraries via the Library Manager.
3. Connect the hardware per the wiring diagram above.
4. Upload the code to your microcontroller.
5. Power the robot — it should self-balance immediately.

### Tuning PID Gains

Open the sketch and adjust these constants:

```cpp
double Kp = 25.0;   // Proportional gain
double Ki = 0.5;    // Integral gain
double Kd = 1.2;    // Derivative gain
```

---

## Project Structure

```
MAWZON---self-balancing-robot/
├── images/
│   ├── robot image.png       # Robot photo
│   └── wiring diagram.png    # Wiring schematic
├── src/                      # Source code (Arduino sketch)
├── .gitignore
└── README.md
```

---

## License

This project is open-source under the MIT License.
