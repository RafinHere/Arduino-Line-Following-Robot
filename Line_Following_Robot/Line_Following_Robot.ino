/*
  Arduino-Based Line Following Robot
  Board: Arduino UNO
  Sensors: 2 digital IR line sensors
  Motor driver: L298N
  Motors: 2 DC geared motors

  Default setup assumes:
  - Black line on a white surface
  - IR sensor output is LOW over the black line
  - L298N ENA/ENB jumpers are removed (PWM speed control)

  If your sensor gives HIGH over the black line, change
  BLACK_LINE_STATE from LOW to HIGH below.
*/

const int LEFT_SENSOR  = 2;
const int RIGHT_SENSOR = 3;

// L298N motor driver pins
const int ENA = 5;   // Left motor speed (PWM)
const int IN1 = 7;
const int IN2 = 8;

const int ENB = 6;   // Right motor speed (PWM)
const int IN3 = 9;
const int IN4 = 10;

// Sensor output when it detects the black line.
// Change LOW to HIGH if your sensors work the opposite way.
const int BLACK_LINE_STATE = LOW;

// Adjust these values (0-255) to tune the robot.
const int BASE_SPEED = 130;
const int TURN_SPEED = 115;
const int SEARCH_SPEED = 105;

void setup() {
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();
  delay(1000);
}

void loop() {
  bool leftOnLine = (digitalRead(LEFT_SENSOR) == BLACK_LINE_STATE);
  bool rightOnLine = (digitalRead(RIGHT_SENSOR) == BLACK_LINE_STATE);

  if (leftOnLine && rightOnLine) {
    // Both sensors see the line: move forward.
    moveForward(BASE_SPEED, BASE_SPEED);
  } 
  else if (leftOnLine && !rightOnLine) {
    // Line is toward the left sensor: steer left.
    moveForward(TURN_SPEED / 2, TURN_SPEED);
  } 
  else if (!leftOnLine && rightOnLine) {
    // Line is toward the right sensor: steer right.
    moveForward(TURN_SPEED, TURN_SPEED / 2);
  } 
  else {
    // Neither sensor sees the line: stop.
    // This simple version waits for the line to come back.
    stopMotors();
  }

  delay(5);
}

void moveForward(int leftSpeed, int rightSpeed) {
  // Left motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Right motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, constrain(leftSpeed, 0, 255));
  analogWrite(ENB, constrain(rightSpeed, 0, 255));
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
