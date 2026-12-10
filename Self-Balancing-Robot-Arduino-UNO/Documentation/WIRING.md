# Wiring reference (verify your exact modules)

## MPU6050 to Arduino UNO
- VCC -> 5V only for breakout boards with onboard 5V regulation/level shifting; otherwise 3.3V
- GND -> GND
- SDA -> A4
- SCL -> A5
- INT -> D2 (optional; not used by included sketch)

## L298N to Arduino UNO
- IN1 -> D7
- IN2 -> D6
- IN3 -> D5
- IN4 -> D4
- ENA -> D11 (PWM)
- ENB -> D10 (PWM)

## Power notes
- Motor battery positive -> L298N motor supply input (within board/motor ratings)
- Battery negative -> L298N GND
- Arduino GND, MPU6050 GND and L298N GND must share a common ground.
- Never connect the motor supply directly to Arduino 5V.
- Check the L298N regulator jumper and the MPU6050 breakout's voltage requirements before powering.
