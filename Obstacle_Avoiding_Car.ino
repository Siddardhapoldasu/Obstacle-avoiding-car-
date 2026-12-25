#include <Servo.h>

// Motor-driver input pins.
// This sketch assumes an L298N-style H-bridge with IN1-IN4 inputs.
// ENA and ENB must be enabled (for example, with the module jumpers).
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5

// Servo and HC-SR04 pins
#define SERVO_PIN 6
#define TRIG_PIN 9
#define ECHO_PIN 10

// Obstacle and servo scan settings
const int OBSTACLE_DISTANCE_CM = 20;
const int SERVO_CENTER = 90;
const int SERVO_LEFT = 150;
const int SERVO_RIGHT = 30;
const unsigned long ECHO_TIMEOUT_US = 30000UL;

Servo sensorServo;

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Returns distance in centimetres, or -1 if no echo is received.
int readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) {
    return -1;
  }

  return (int)(duration * 0.0343f / 2.0f);
}

// Move the sensor, allow it to settle, then measure that direction.
int scanAtAngle(int angle) {
  sensorServo.write(angle);
  delay(350);
  return readDistanceCm();
}

void avoidObstacle() {
  stopCar();
  delay(250);

  moveBackward();
  delay(400);
  stopCar();
  delay(200);

  Serial.println("Obstacle detected. Scanning left and right...");

  int leftDistance = scanAtAngle(SERVO_LEFT);
  int rightDistance = scanAtAngle(SERVO_RIGHT);

  sensorServo.write(SERVO_CENTER);
  delay(250);

  Serial.print("Left distance: ");
  Serial.println(leftDistance);
  Serial.print("Right distance: ");
  Serial.println(rightDistance);

  // Do not choose a direction if neither measurement is valid.
  if (leftDistance < 0 && rightDistance < 0) {
    Serial.println("No valid readings. Car remains stopped.");
    stopCar();
    return;
  }

  // Use the measured side only when it reports enough clearance.
  if (leftDistance >= 0 && leftDistance > rightDistance &&
      leftDistance > OBSTACLE_DISTANCE_CM) {
    Serial.println("More space on the left. Turning left.");
    turnLeft();
    delay(500);
  } else if (rightDistance >= 0 &&
             rightDistance > OBSTACLE_DISTANCE_CM) {
    Serial.println("More space on the right. Turning right.");
    turnRight();
    delay(500);
  } else if (leftDistance > OBSTACLE_DISTANCE_CM) {
    Serial.println("More space on the left. Turning left.");
    turnLeft();
    delay(500);
  } else {
    Serial.println("Both directions are blocked or unclear. Staying stopped.");
  }

  stopCar();
  delay(150);
}

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  sensorServo.attach(SERVO_PIN);
  sensorServo.write(SERVO_CENTER);

  Serial.begin(9600);
  stopCar();
  delay(500);

  Serial.println("Servo-scanning obstacle avoidance car ready.");
}

void loop() {
  sensorServo.write(SERVO_CENTER);
  delay(60);

  int distance = readDistanceCm();

  Serial.print("Front distance: ");
  Serial.println(distance);

  // Stop if the sensor did not return a valid measurement.
  if (distance < 0) {
    stopCar();
    delay(100);
    return;
  }

  if (distance <= OBSTACLE_DISTANCE_CM) {
    avoidObstacle();
  } else {
    moveForward();
  }

  delay(50);
}
