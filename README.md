# Arduino Ultrasonic Obstacle-Response Car

An Arduino Uno robot-car prototype that measures the distance to an object with an HC-SR04 ultrasonic sensor and changes its movement when an object is detected nearby.

## Hardware

- Arduino Uno
- HC-SR04 ultrasonic sensor
- DC motors and robot-car chassis
- H-bridge motor driver (confirm the exact driver board/IC and its pinout before wiring)
- Jumper wires and power supply

> The repository documentation previously named an L298N, but the exact driver model has not been verified. This README therefore uses the generic term "motor driver" rather than guessing the board model.

## Pin Assignments Used by the Sketch

| Signal | Arduino pin |
|---|---:|
| Motor driver input 1 | D2 |
| Motor driver input 2 | D3 |
| Motor driver input 3 | D4 |
| Motor driver input 4 | D5 |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |

The motor-driver input pins must be connected to the corresponding Arduino pins. Check the actual driver's logic and power requirements before connecting the motors.

## Current Program Behaviour

1. The car moves forward while the measured distance is greater than 20 cm.
2. At a distance of 20 cm or less, the car stops for 300 ms.
3. It reverses for 700 ms, then stops for 300 ms.
4. It performs a right turn for 600 ms.
5. The loop measures the distance again and repeats the logic.

## Important Scope Notes

- The current sketch does **not** contain servo control.
- It does **not** scan left and right or compare clearances.
- After reversing, it always commands a right turn.
- The behaviour described above matches `Obstacle_Avoiding_Car.ino`; do not describe this version as servo-based or as selecting the clearest path.

## Source

- `Obstacle_Avoiding_Car.ino` — Arduino sketch
- `VID-20260526-WA0009.mp4` — project demonstration video

## Author

Poldasu Govardhan Siddardha
