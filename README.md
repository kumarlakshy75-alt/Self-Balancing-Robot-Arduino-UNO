# Self-Balancing Robot using Arduino UNO and MPU6050

An Arduino UNO-based two-wheel self-balancing robot project using an MPU6050 accelerometer and gyroscope sensor with an L298N motor driver.

## Project Overview

The objective of this project is to understand how a two-wheel robot can maintain its upright position using sensor feedback and motor control.

The MPU6050 measures the robot's tilt and angular velocity. Arduino UNO processes the sensor readings and sends control signals to the L298N motor driver to operate the DC motors.

## Components Required

- Arduino UNO
- MPU6050 Accelerometer and Gyroscope
- L298N Motor Driver
- 2 BO Geared DC Motors
- 2 Wheels
- Battery Pack
- Robot Chassis
- Jumper Wires

## Pin Connections

| Component | Arduino UNO Pin |
|---|---|
| MPU6050 SDA | A4 |
| MPU6050 SCL | A5 |
| MPU6050 VCC | 5V* |
| MPU6050 GND | GND |
| L298N IN1 | D7 |
| L298N IN2 | D6 |
| L298N IN3 | D5 |
| L298N IN4 | D4 |
| L298N ENA | D11 |
| L298N ENB | D10 |

*Check your MPU6050 breakout board's voltage requirements before connecting it.*

## Working Principle

1. MPU6050 detects the robot's tilt and angular velocity.
2. Arduino UNO reads and processes the sensor data.
3. A complementary filter combines accelerometer and gyroscope measurements.
4. A PID-style control calculation determines the correction signal.
5. L298N drives the motors according to the control output.

## Software and Libraries

- Arduino IDE
- Adafruit MPU6050
- Adafruit Unified Sensor
- Adafruit BusIO

## Repository Structure

```text
Self-Balancing-Robot-Arduino-UNO/
├── Code/
│   └── Self_Balancing_Robot.ino
├── Documentation/
│   ├── PROJECT_NOTES.md
│   └── WIRING.md
├── Images/
├── Libraries/
│   └── Required_Libraries.txt
├── README.md
├── LICENSE
└── .gitignore
```

## Project Status

- Repository and starter firmware prepared.
- Hardware calibration and testing pending.
- Motor direction and sensor orientation need verification.
- Controller parameters require tuning for the actual robot.

**Note:** The included firmware is an independently prepared reference implementation, not the original source code from the referenced tutorial. It has not yet been verified on physical hardware.

## Reference Tutorial

[Self Balancing Robot using Arduino & MPU6050 – Science 4 U](https://www.youtube.com/watch?v=pbJbpHjC3v0)

## Author

Lakshy Kuma

GitHub: [kumarlakshy75-alt](https://github.com/kumarlakshy75-alt)

## License

This project's independently prepared starter code and documentation are released under the MIT License. Third-party libraries and tutorial materials remain subject to their respective licenses.
