/*
 * ============================================================
 *  Obstacle Avoiding Robot
 * ============================================================
 *  Board      : Arduino Uno R3
 *  Driver     : L298N dual H-bridge motor driver
 *  Sensor     : HC-SR04 ultrasonic distance sensor (on a servo)
 *  Actuators  : 2x DC gear motors, 1x SG90 servo
 *
 *  How it works:
 *    1. The robot drives forward while the path ahead is clear.
 *    2. If an obstacle is closer than OBSTACLE_DISTANCE_CM,
 *       it stops and reverses for a moment.
 *    3. The servo turns the sensor left, then right, and
 *       measures the free distance on each side.
 *    4. The robot turns toward the side with more free space.
 *       If both sides are blocked, it stops and tries again.
 *
 *  Note: This sketch uses delay() for simplicity, so the robot
 *  is "blind" while it is turning or scanning.
 * ============================================================
 */

#include <Servo.h>


// ============================================================
// PIN DEFINITIONS
// ============================================================

// Ultrasonic sensor
const int TRIG_PIN = 7;
const int ECHO_PIN = 4;

// Servo (carries the ultrasonic sensor)
const int SERVO_PIN = 8;

// L298N motor driver - speed (PWM) pins
const int ENA = 3;    // Left motor speed
const int ENB = 11;   // Right motor speed

// L298N motor driver - direction pins
const int IN1 = 5;    // Left motor
const int IN2 = 6;    // Left motor
const int IN3 = 9;    // Right motor
const int IN4 = 10;   // Right motor


// ============================================================
// SETTINGS (tune these for your robot)
// ============================================================

// Distances (cm)
const int OBSTACLE_DISTANCE_CM = 20;   // Stop and avoid if closer than this
const int MIN_SAFE_DISTANCE_CM = 20;   // Side must be at least this free to turn into

// Motor speed (0-255 PWM)
const int MOTOR_SPEED = 100;

// Timing (ms)
const int REVERSE_TIME_MS = 400;       // How long to back up
const int TURN_TIME_MS    = 600;       // How long to turn

// Servo angles (degrees)
const int SERVO_CENTER = 90;
const int SERVO_LEFT   = 150;
const int SERVO_RIGHT  = 30;

// Ultrasonic sensor
const unsigned long ECHO_TIMEOUT_US = 30000UL;   // Max wait for echo (about 5 m)
const float US_TO_CM = 58.2;                     // Microseconds per cm (round trip)


// ============================================================
// GLOBAL OBJECTS
// ============================================================

Servo myServo;


// ============================================================
// FUNCTION DECLARATIONS
// ============================================================

// Sensing
int measureDistance();
int scanLeft();
int scanRight();

// Movement
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stopMotors();

// Decision making
void chooseDirection();


// ============================================================
// SETUP
// ============================================================

void setup() {
  Serial.begin(9600);

  // Ultrasonic sensor
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Motor driver
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Servo: face the sensor straight ahead
  myServo.attach(SERVO_PIN);
  myServo.write(SERVO_CENTER);

  stopMotors();

  Serial.println("Robot initialized!");
}


// ============================================================
// MAIN LOOP
// ============================================================

void loop() {
  int frontDistance = measureDistance();

  Serial.print("Front: ");
  Serial.println(frontDistance);

  if (frontDistance == 0) {
    // No echo received: reading is invalid, so stay safe and stop
    stopMotors();
    Serial.println("Invalid front reading");

  } else if (frontDistance > OBSTACLE_DISTANCE_CM) {
    // Path is clear
    moveForward();

  } else {
    // Obstacle detected
    stopMotors();
    Serial.println("Obstacle detected!");

    // Step 1: Back away from the obstacle
    moveBackward();
    delay(REVERSE_TIME_MS);

    // Step 2: Stop before scanning
    stopMotors();
    delay(200);

    // Step 3: Look left and right, then turn
    chooseDirection();
  }

  delay(100);
}


// ============================================================
// SENSING FUNCTIONS
// ============================================================

/*
 * Measures distance using the ultrasonic sensor.
 * Returns the distance in cm, or 0 if no echo was received
 * (out of range or sensor error).
 */
int measureDistance() {
  // Send a clean 10 us trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure how long the echo pin stays HIGH
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) {
    return 0;   // Timeout: invalid reading
  }

  return (int)(duration / US_TO_CM);
}

/*
 * Turns the servo left, measures the distance,
 * then returns the servo to center.
 */
int scanLeft() {
  myServo.write(SERVO_LEFT);
  delay(500);   // Wait for servo to reach position

  int leftDistance = measureDistance();

  myServo.write(SERVO_CENTER);
  delay(300);

  return leftDistance;
}

/*
 * Turns the servo right, measures the distance,
 * then returns the servo to center.
 */
int scanRight() {
  myServo.write(SERVO_RIGHT);
  delay(500);   // Wait for servo to reach position

  int rightDistance = measureDistance();

  myServo.write(SERVO_CENTER);
  delay(300);

  return rightDistance;
}


// ============================================================
// MOVEMENT FUNCTIONS
// ============================================================

/* Both motors forward. */
void moveForward() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

/* Both motors backward. */
void moveBackward() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

/* Stops both motors. */
void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

/* Turns right: left motor runs, right motor is off. */
void turnRight() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

/* Turns left: right motor runs, left motor is off. */
void turnLeft() {
  analogWrite(ENA, 0);
  analogWrite(ENB, MOTOR_SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}


// ============================================================
// DECISION MAKING
// ============================================================

/*
 * Scans both sides and turns toward the one with more free space.
 *   - Both readings invalid  -> stop
 *   - Left is safe and larger -> turn left
 *   - Right is safe           -> turn right
 *   - Otherwise               -> stop (both blocked)
 */
void chooseDirection() {
  int leftDistance  = scanLeft();
  int rightDistance = scanRight();

  Serial.print("Left: ");
  Serial.println(leftDistance);

  Serial.print("Right: ");
  Serial.println(rightDistance);

  if (leftDistance == 0 && rightDistance == 0) {
    // Neither side gave a valid reading
    stopMotors();
    Serial.println("Both readings invalid");

  } else if (leftDistance > MIN_SAFE_DISTANCE_CM &&
             leftDistance > rightDistance) {
    // Left has more room
    Serial.println("Choosing LEFT");
    turnLeft();
    delay(TURN_TIME_MS);
    stopMotors();

  } else if (rightDistance > MIN_SAFE_DISTANCE_CM) {
    // Right has enough room
    Serial.println("Choosing RIGHT");
    turnRight();
    delay(TURN_TIME_MS);
    stopMotors();

  } else {
    // No safe direction found
    stopMotors();
    Serial.println("Both directions blocked");
  }
}
