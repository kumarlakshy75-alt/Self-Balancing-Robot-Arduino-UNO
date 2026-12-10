# Self-Balancing Robot using Arduino UNO and MPU6050

An Arduino UNO two-wheel self-balancing robot reference project using an MPU6050 IMU and an L298N motor driver.

> **Project status:** This repository currently contains an independently prepared reference implementation and documentation based on the components and connection information described in the tutorial below. It is **not** the original creator's source-code package, and it has **not** been verified on the user's physical robot. Do not describe it as hardware-tested until it has been tested.

## Reference tutorial

- [Self Balancing Robot using Arduino & MPU 6050 — Science 4 U](https://www.youtube.com/watch?v=pbJbpHjC3v0)

Please credit the tutorial creator when referencing their build. This repository's firmware is an independent starter implementation, not a copy of the creator's code.

## Main components

- Arduino UNO
- MPU6050 accelerometer/gyroscope module
- L298N dual H-bridge motor driver
- Two BO geared DC motors and wheels
- Battery pack suitable for the motors and driver
- Chassis, mounting hardware and jumper wires

## Pin connections (verify on your actual hardware)

| Module / driver | Arduino UNO |
|---|---:|
| L298N IN1 | D7 |
| L298N IN2 | D6 |
| L298N IN3 | D5 |
| L298N IN4 | D4 |
| L298N ENA | D11 (PWM) |
| L298N ENB | D10 (PWM) |
| MPU6050 SDA | A4 |
| MPU6050 SCL | A5 |
| MPU6050 INT | D2 (not used by this starter sketch) |
| MPU6050 VCC | 5V only if your breakout board supports 5V input; otherwise use 3.3V |
| MPU6050 GND | GND |

**Power:** Motor supply connects to the L298N motor-supply input within the driver's rated range. Connect Arduino, sensor and driver grounds together. Do not power motors from the Arduino 5V pin. Confirm your specific L298N board's regulator/jumper arrangement before powering the Arduino from it.

## Software

Install Arduino IDE and these libraries through Library Manager:
1. Adafruit MPU6050
2. Adafruit Unified Sensor
3. Adafruit BusIO (dependency; often installed automatically)

Open `Code/Self_Balancing_Robot.ino`, select **Arduino UNO**, select the correct COM port, then compile and upload.

## Calibration and safety

The MPU6050 axis depends on how the sensor is mounted. The example uses accelerometer Y/Z and gyro X. If your board is mounted differently, the angle calculation and gyro axis must be adapted.

Before allowing the wheels to touch the floor:
1. Secure the robot and lift the wheels clear of the ground.
2. Confirm the sensor angle changes in the expected direction when tilting the chassis.
3. Test each motor's direction at low PWM.
4. Confirm that the motor correction pushes the base back under the direction of the fall.
5. Tune `setpointDeg`, `Kp`, `Ki`, `Kd`, and `MAX_PWM` gradually.
6. Use a stable, correctly rated battery and secure all wiring.

A self-balancing robot can move suddenly. Keep hands, cables and loose objects away from the wheels. Use a physical power switch and do not leave it unattended.

## Repository layout

- `Code/` — Arduino firmware
- `Documentation/` — wiring and project notes
- `Images/` — add your own photographs of the actual robot here
- `Libraries/` — library list

## Contributions and attribution

This repository documents an Arduino-based learning project. The linked tutorial is a reference for the build concept and wiring. The firmware and documentation in this repository are independently prepared starter materials and should be tested and adapted to the actual hardware.

## License

The independent starter code and documentation are released under the MIT License. Third-party names, tutorial material and hardware-library copyrights remain with their respective owners.
## Project Images

![Self Balancing Robot](Images/circuit-diagram.webp)
