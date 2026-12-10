# Project Notes: Self-Balancing Robot

## Objective
Build a two-wheel robot that estimates its body tilt using an MPU6050 inertial measurement unit and drives two DC motors to reduce the tilt error.

## Principle of operation
The MPU6050 provides accelerometer and gyroscope measurements. The accelerometer estimates the gravity direction but is affected by motion; the gyroscope measures angular velocity but drifts when integrated. A complementary filter combines the two estimates. A PID-style controller computes a motor command from the difference between the measured tilt and the target setpoint.

## Hardware blocks
Battery pack -> L298N motor driver -> two DC motors
Arduino UNO <-> MPU6050 over I2C
Arduino UNO -> L298N direction and PWM control pins

## Firmware status
The included sketch is an independent starter implementation. Its axis selection, motor direction, setpoint and controller gains are chassis-dependent. It is not claimed to be the exact source from the video and has not been hardware-tested.

## Validation checklist
- [ ] MPU6050 is detected over I2C.
- [ ] Tilt angle changes smoothly and in the correct direction.
- [ ] Both motors rotate in the intended direction.
- [ ] Motor response corrects rather than increases the fall.
- [ ] Setpoint and gains are tuned gradually.
- [ ] Robot can balance reliably in repeated supervised tests.

## Reference
Science 4 U, “Self Balancing Robot using Arduino & MPU 6050 || Step by step Tutorial”, https://www.youtube.com/watch?v=pbJbpHjC3v0
