# Obstacle-Avoiding-Robot-Using-Arduino
An Arduino-based robot car that drives forward, detects obstacles with an ultrasonic sensor mounted on a servo, and turns toward the side with more free space.

![alt](https://github.com/digbijoy1908/Obstacle-Avoiding-Robot-Using-Arduino/blob/d055a3981175381ca38616cf46b69374eae26807/Obstacle_avoiding_image.jpeg)

## How It Works

1. Drive forward while the path is clear.
2. If an obstacle is closer than 20 cm, stop and reverse briefly.
3. Rotate the servo to scan left, then right, and measure the distance on each side.
4. Turn toward the side with more free space. If both sides are blocked, stop and try again.

## Components

| Part | Quantity |
|------|----------|
| Arduino Uno R3 | 1 |
| L298N motor driver | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| Servo motor (SG90) | 1 |
| DC gear motors with wheels | 2 |
| 18650 Li-ion batteries (with holder) | 2 |
| Jumper wires, chassis, switch | - |


## Circuit Diagram

![alt](https://github.com/digbijoy1908/Obstacle-Avoiding-Robot-Using-Arduino/blob/65f14886309ef60571d921c6ae4f60c8cd601f31/obstacle-avoiding-robot.png)

## Pin Connections

| Component | Arduino Pin |
|-----------|-------------|
| Ultrasonic TRIG | D7 |
| Ultrasonic ECHO | D4 |
| Servo signal | D8 |
| L298N ENA | D3 (PWM) |
| L298N IN1 | D5 |
| L298N IN2 | D6 |
| L298N IN3 | D9 |
| L298N IN4 | D10 |
| L298N ENB | D11 (PWM) |

**Power notes**
- Power the L298N from the 2x 18650 battery pack.
- Connect the Arduino GND, L298N GND, and battery GND together (common ground).
- Power the sensor and servo from the 5V rail.

## Settings

All tunable values are at the top of `obstacle_avoiding_robot.ino`:

| Constant | Default | Description |
|----------|---------|-------------|
| `OBSTACLE_DISTANCE_CM` | 20 | Distance at which the robot reacts |
| `MIN_SAFE_DISTANCE_CM` | 20 | Minimum free space needed to turn into a side |
| `MOTOR_SPEED` | 100 | PWM speed (0-255) |
| `REVERSE_TIME_MS` | 400 | Reverse duration |
| `TURN_TIME_MS` | 600 | Turn duration |

## Getting Started

1. Clone this repository.
2. Open `obstacle_avoiding_robot.ino` in the Arduino IDE.
3. Select **Arduino Uno** as the board and the correct COM port.
4. Upload the sketch.
5. Open the Serial Monitor at **9600 baud** to see distance readings.

The `Servo` library is included with the Arduino IDE, so no extra installation is needed.

## Troubleshooting

- **Robot turns the wrong way or drives backward:** swap the two wires of that motor on the L298N output terminals.
- **Robot does not move:** increase `MOTOR_SPEED` (try 150), and check batteries and the ENA/ENB jumpers.
- **Constant "Invalid front reading":** check TRIG/ECHO wiring and 5V power to the sensor.

## Future Improvements

- Replace `delay()` with `millis()` for non-blocking behavior
- Smoother turning using both motors
- Add a wiring diagram image

## Author

### Digbijoy Chakroborty
### digbijoycb1908@gmail.com
