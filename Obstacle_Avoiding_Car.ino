#include <AFMotor.h>
#include <Servo.h>

// L293D shield V1: M1/M2 = left, M3/M4 = right.
// Swap motor leads if a wheel rotates in the wrong direction.
AF_DCMotor m1(1), m2(2), m3(3), m4(4);
Servo scanner;

const byte TRIG = A0, ECHO = A1, SERVO_PIN = 10;
const int LIMIT_CM = 20;
const int CENTER = 90, LEFT = 150, RIGHT = 30;
const byte SPEED = 150;

void drive(int left, int right) {
  AF_DCMotor* motors[] = {&m1, &m2, &m3, &m4};
  for (byte i = 0; i < 4; i++) {
    int v = i < 2 ? left : right;
    motors[i]->setSpeed(abs(v));
    motors[i]->run(v > 0 ? FORWARD : v < 0 ? BACKWARD : RELEASE);
  }
}

int distanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long t = pulseIn(ECHO, HIGH, 30000UL);
  if (t == 0) return -1;
  return (int)(t / 58UL);
}

int scan(int angle) {
  scanner.write(angle);
  delay(400);
  int d = distanceCm();
  delay(60);
  int d2 = distanceCm();
  return d >= 0 && d2 >= 0 ? min(d, d2) : -1;
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  scanner.attach(SERVO_PIN);
  scanner.write(CENTER);
  Serial.begin(9600);
  drive(0, 0);
  delay(500);
}

void loop() {
  int front = distanceCm();
  if (front < 0) {
    drive(0, 0);
    delay(100);
    return;
  }
  if (front > LIMIT_CM) {
    drive(SPEED, SPEED);
    delay(50);
    return;
  }

  drive(0, 0);
  delay(200);
  drive(-SPEED, -SPEED);
  delay(300);
  drive(0, 0);
  delay(200);

  int left = scan(LEFT);
  int right = scan(RIGHT);
  scanner.write(CENTER);
  delay(400);
  Serial.print("Left: "); Serial.print(left);
  Serial.print(" cm, right: "); Serial.println(right);

  if (left > LIMIT_CM && left >= right) {
    drive(-SPEED, SPEED);
    delay(450);
  } else if (right > LIMIT_CM) {
    drive(SPEED, -SPEED);
    delay(450);
  }
  drive(0, 0);
  delay(100);
}
