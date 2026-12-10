/*
  Self-Balancing Robot - Arduino UNO + MPU6050 + L298N
  Independent reference implementation based on the component/wiring
  information in the tutorial linked in README.md.

  IMPORTANT:
  - This is starter/reference firmware, not the creator's downloaded source.
  - Motor direction, sensor axis, setpoint and PID gains MUST be calibrated
    for the actual chassis before use.
  - Raise the robot's wheels off the ground for initial direction tests.
  - Do not leave the robot unattended while powered.

  Required libraries:
  - Adafruit MPU6050
  - Adafruit Unified Sensor
  - Adafruit BusIO (dependency)
*/

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

// L298N wiring from the referenced tutorial (verify against your actual board)
const uint8_t IN1 = 7;
const uint8_t IN2 = 6;
const uint8_t IN3 = 5;
const uint8_t IN4 = 4;
const uint8_t ENA = 11;  // PWM
const uint8_t ENB = 10;  // PWM

// Select the correct tilt axis for the way the MPU6050 is mounted.
// This example uses X-axis gyro and Y/Z accelerometer geometry.
const float RAD_TO_DEG_F = 57.2957795f;
const float COMPLEMENTARY_ALPHA = 0.98f;

// Tune these values only after confirming sensor and motor directions.
float setpointDeg = 0.0f;
float Kp = 18.0f;
float Ki = 0.0f;
float Kd = 0.8f;

float angleDeg = 0.0f;
float integral = 0.0f;
float previousError = 0.0f;
unsigned long previousMicros = 0;
unsigned long lastPrintMs = 0;

const int MIN_PWM = 0;
const int MAX_PWM = 180;      // conservative initial limit
const float FALL_ANGLE_DEG = 35.0f;
const float INTEGRAL_LIMIT = 80.0f;

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Set both motors to the same signed command.
// If one motor runs opposite to the other, reverse that motor's wiring
// or invert its direction logic after confirming the chassis wiring.
void driveMotors(int command) {
  command = constrain(command, -MAX_PWM, MAX_PWM);
  int pwm = abs(command);

  if (command > 0) {
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  } else if (command < 0) {
    digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  } else {
    stopMotors();
    return;
  }

  analogWrite(ENA, pwm);
  analogWrite(ENB, pwm);
}

bool readTilt(float dt) {
  sensors_event_t accel, gyro, temp;
  if (!mpu.getEvent(&accel, &gyro, &temp)) {
    stopMotors();
    return false;
  }

  // Accelerometer angle estimate for the selected mounting orientation.
  float accelAngle = atan2(accel.acceleration.y,
                           accel.acceleration.z) * RAD_TO_DEG_F;

  // Gyroscope X angular velocity is reported in rad/s.
  float gyroRateDeg = gyro.gyro.x * RAD_TO_DEG_F;

  angleDeg = COMPLEMENTARY_ALPHA * (angleDeg + gyroRateDeg * dt)
           + (1.0f - COMPLEMENTARY_ALPHA) * accelAngle;
  return true;
}

void setup() {
  Serial.begin(115200);
  Wire.begin();

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  stopMotors();

  if (!mpu.begin()) {
    Serial.println(F("ERROR: MPU6050 not detected. Check VCC, GND, SDA, SCL."));
    while (true) {
      stopMotors();
      delay(500);
    }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  delay(500);
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);
  angleDeg = atan2(accel.acceleration.y,
                   accel.acceleration.z) * RAD_TO_DEG_F;

  previousMicros = micros();
  Serial.println(F("Self-balancing robot reference firmware started."));
  Serial.println(F("Keep wheels lifted during first motor-direction tests."));
}

void loop() {
  unsigned long now = micros();
  float dt = (now - previousMicros) / 1000000.0f;
  if (dt <= 0.0f || dt > 0.1f) {
    previousMicros = now;
    stopMotors();
    return;
  }
  previousMicros = now;

  if (!readTilt(dt)) return;

  // Safety cutoff: stop drive if the chassis is far from upright.
  if (abs(angleDeg - setpointDeg) > FALL_ANGLE_DEG) {
    integral = 0.0f;
    previousError = 0.0f;
    stopMotors();
    return;
  }

  float error = setpointDeg - angleDeg;
  integral += error * dt;
  integral = constrain(integral, -INTEGRAL_LIMIT, INTEGRAL_LIMIT);

  float derivative = (error - previousError) / dt;
  previousError = error;

  float output = Kp * error + Ki * integral + Kd * derivative;
  int motorCommand = (int)constrain(output, -MAX_PWM, MAX_PWM);
  driveMotors(motorCommand);

  if (millis() - lastPrintMs >= 100) {
    lastPrintMs = millis();
    Serial.print(F("Angle: "));
    Serial.print(angleDeg, 2);
    Serial.print(F(" deg | Error: "));
    Serial.print(error, 2);
    Serial.print(F(" | PWM: "));
    Serial.println(motorCommand);
  }
}
