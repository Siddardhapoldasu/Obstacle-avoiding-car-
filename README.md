# Servo-Based Obstacle Avoidance Car

An Arduino UNO robot car using an L293D motor shield, HC-SR04 ultrasonic sensor and MG90S servo to detect obstacles and choose a clearer direction.

![L293D obstacle avoidance car wiring diagram](images/wiring-diagram.svg)

## Hardware

- Arduino UNO
- MH Electronics L293D Motor Driver Shield V1 (pictured in the original project)
- HC-SR04 ultrasonic distance sensor
- MG90S metal gear micro servo
- Four DC geared motors and wheels
- Robot chassis, battery pack, sensor bracket and jumper wires

## Connections

Stack the motor shield on the UNO. The sketch uses these logical connections:

| Component | Connection |
|---|---|
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | A0 |
| HC-SR04 ECHO | A1 |
| MG90S yellow signal | SER1 / D10 |
| MG90S red | Servo 5V |
| MG90S brown | Servo GND |
| Left motors | M1, M2 |
| Right motors | M3, M4 |
| Motor battery positive | EXT_PWR +M |
| Motor battery negative | EXT_PWR GND |

The motor positions are an assumed arrangement; swap motor leads if forward movement or turning is reversed. Check the actual shield's SER1 pin order and power jumper before connecting the battery. Use a motor-rated supply; do not power motors from Arduino I/O. Verify that the 5V supply can support the servo's load.

## Operation

1. Point the sensor forward at 90 degrees and measure distance.
2. Drive forward when distance exceeds 20 cm.
3. Stop on an invalid front reading.
4. At 20 cm or less, stop and briefly reverse.
5. Scan left (150 degrees) and right (30 degrees), taking two readings at each angle.
6. Turn toward the side with the greater valid clearance above 20 cm.
7. Stop if neither side is clear; return the sensor to center and repeat.

## Software setup

1. Install Arduino IDE.
2. Install the Adafruit Motor Shield library (AFMotor) for the original V1 shield. Do not use the V2 library.
3. Install the Servo library if needed.
4. Open `Obstacle_Avoiding_Car.ino`, select Arduino UNO and the correct port.
5. Upload and test with the wheels raised off the ground first.

The Arduino sketch uses the C++ Arduino environment and AFMotor to control the shield.

## Testing and limitations

- This version is written for the pictured L293D shield, not an L298N module.
- The code and wiring have not been physically tested in this update. Verify motor directions, servo angles and sensor readings before presenting them as demonstrated.
- Fixed reverse and turn durations may need calibration.
- If servo angles are reversed, swap the LEFT and RIGHT values.
- Check battery voltage, motor stall current and shield ratings before use.
- The existing repository video predates this update; it does not establish that servo scanning has been tested.

## Files

- `Obstacle_Avoiding_Car.ino` — Arduino control code
- `images/wiring-diagram.svg` — logical wiring reference
- `VID-20260526-WA0009.mp4` — original project video
