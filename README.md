# Servo-Scanning Obstacle Avoidance Car

An Arduino Uno robot car that uses an HC-SR04 ultrasonic sensor mounted on a servo motor to measure the distance in front, scan left and right when an obstacle is detected, and turn toward the side with more measured clearance.

## How It Works

1. The servo points the ultrasonic sensor forward (90 degrees).
2. The Arduino measures the distance to an obstacle.
3. If the distance is greater than 20 cm, the car moves forward.
4. If an obstacle is detected within 20 cm, the car stops and briefly reverses.
5. The servo turns the ultrasonic sensor left (150 degrees) and takes a distance reading.
6. The servo turns the sensor right (30 degrees) and takes another distance reading.
7. The Arduino compares the two measurements and turns toward the side with more clearance, provided that side reports more than 20 cm.
8. If neither direction has a valid, sufficiently clear reading, the car remains stopped.

## Hardware

- Arduino Uno
- HC-SR04 ultrasonic distance sensor
- Servo motor (for example, an SG90-compatible servo)
- Dual H-bridge motor driver with four direction inputs
- DC motors and robot-car chassis
- Battery supply for the motors
- Regulated 5 V supply suitable for the servo
- Jumper wires

## Wiring Used by the Sketch

### Motor driver

| Motor driver input | Arduino pin |
|---|---:|
| IN1 | D2 |
| IN2 | D3 |
| IN3 | D4 |
| IN4 | D5 |

The sketch assumes an **L298N-style driver module** with four separate direction inputs. ENA and ENB must be enabled (for example, by fitting the module's enable jumpers). If using a different motor-driver board or an L293D motor shield, its wiring and control library may be different; do not assume this pinout will work.

### Servo motor

| Servo wire | Connection |
|---|---|
| Signal | D6 |
| VCC | Regulated 5 V supply |
| GND | Common GND |

### HC-SR04 ultrasonic sensor

| HC-SR04 pin | Arduino pin |
|---|---|
| VCC | 5 V |
| GND | GND |
| TRIG | D9 |
| ECHO | D10 |

**Power and wiring precautions**

- Use a suitable separate supply for the motors; do not power DC motors directly from an Arduino I/O pin.
- A servo can draw current spikes. Use a regulated 5 V supply with enough current capacity rather than relying on the Arduino 5 V pin.
- Connect the grounds of the Arduino, motor-driver supply and servo supply together.
- Check the exact motor-driver board labels and ratings before wiring.

## Software

- Arduino IDE
- Arduino Servo library (available through the Arduino IDE Library Manager if it is not already installed)

Open `Obstacle_Avoiding_Car.ino`, select the correct Arduino board and port, then upload the sketch.

## Adjustable Settings

The main settings are defined near the top of the sketch:

- `OBSTACLE_DISTANCE_CM`: obstacle detection threshold (default 20 cm).
- `SERVO_CENTER`: forward-facing servo position (default 90 degrees).
- `SERVO_LEFT`: left scan position (default 150 degrees).
- `SERVO_RIGHT`: right scan position (default 30 degrees).

Servo angles may need calibration depending on how the sensor is mounted. If left and right movement are reversed, adjust the two scan angles. If a motor turns in the opposite direction, check the motor wiring and driver input mapping.

## Current Scope and Limitations

- The servo scans two directions (left and right); it does not perform continuous 180-degree scanning.
- The car selects the side with the larger valid distance measurement, provided it is above the configured obstacle threshold.
- If neither direction has a valid and sufficiently clear reading, the car stops.
- Turning and reverse durations are fixed delays and may need adjustment for the chassis, motor speed and battery level.
- The sketch is written for an L298N-style four-input H-bridge arrangement. It is not directly compatible with every L293D shield.
- Hardware behaviour, motor direction, servo orientation and sensor readings must be tested on the actual vehicle before describing the feature as verified.

## Repository Files

- `Obstacle_Avoiding_Car.ino` — Arduino control program.
- `README.md` — wiring, operation and setup instructions.
- `VID-20260526-WA0009.mp4` — existing project demonstration video (check that it shows the updated servo-scanning behaviour before presenting it as evidence).

## Author

Poldasu Govardhan Siddardha
