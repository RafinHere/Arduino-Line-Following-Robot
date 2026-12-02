# Arduino-Based Line Following Robot

An autonomous line-following robot built with an Arduino UNO, two IR line sensors and an L298N motor driver. The robot reads the surface using its IR sensors and adjusts the speed of its two DC motors to follow a line.

## Project overview

This project was developed as part of an EEE sub-course. It demonstrates basic robotics, sensor input, motor control and embedded programming using the Arduino IDE.

## Features

- Detects a line using two digital IR sensors
- Controls two DC motors through an L298N motor driver
- Moves forward when both sensors detect the line
- Steers left or right when only one sensor detects the line
- Stops when neither sensor detects the line
- Adjustable motor speed and sensor logic in the Arduino sketch

## Components

| Component | Quantity |
|---|---:|
| Arduino UNO | 1 |
| Digital IR line-tracking sensor modules | 2 |
| L298N dual H-bridge motor driver | 1 |
| DC geared motors | 2 |
| Robot chassis with wheels | 1 |
| Battery pack suitable for the motors | 1 |
| Jumper wires | As required |
| Caster wheel (if needed) | 1 |

## Wiring

### IR sensors

| Sensor pin | Arduino UNO |
|---|---|
| Left sensor OUT | D2 |
| Right sensor OUT | D3 |
| Both sensor VCC | 5V |
| Both sensor GND | GND |

### L298N motor driver

| L298N pin | Arduino UNO / connection |
|---|---|
| ENA | D5 (remove ENA jumper) |
| IN1 | D7 |
| IN2 | D8 |
| IN3 | D9 |
| IN4 | D10 |
| ENB | D6 (remove ENB jumper) |
| GND | Arduino GND and battery negative |
| OUT1 / OUT2 | Left DC motor |
| OUT3 / OUT4 | Right DC motor |
| Motor supply `+12V` / `Vs` | Suitable motor battery positive |

**Important:** Connect the Arduino GND, L298N GND and battery negative together (common ground). Power the motors from a suitable external battery through the motor driver's motor-supply input. Do not try to power the motors from the Arduino 5V pin. Check the voltage rating of your motors and driver before connecting the battery.

The L298N board's 5V regulator/jumper arrangement varies by module. Do not connect its 5V output to the Arduino 5V pin unless you have checked the module documentation and power arrangement. A safe beginner setup is to power the Arduino through USB and power the motors separately, with grounds connected.

## Arduino IDE setup

1. Install the Arduino IDE.
2. Connect the Arduino UNO to your computer using a USB cable.
3. Open `Line_Following_Robot/Line_Following_Robot.ino`.
4. In Arduino IDE, select **Tools → Board → Arduino AVR Boards → Arduino UNO**.
5. Select the correct port under **Tools → Port**.
6. Click **Verify** to compile the sketch.
7. Click **Upload** to upload it to the board.

No extra Arduino library is required.

## Sensor calibration

1. Place the robot on the actual track surface.
2. Adjust the small potentiometer on each IR sensor module until its indicator/output changes reliably between the black line and white surface.
3. Check whether the sensor output is LOW or HIGH over the black line. If it is HIGH, change this line in the sketch:

   ```cpp
   const int BLACK_LINE_STATE = LOW;
   ```

   to:

   ```cpp
   const int BLACK_LINE_STATE = HIGH;
   ```

4. Keep both sensors close to the floor, usually around 5–15 mm, depending on the sensor module.
5. Test the motors with the wheels lifted before placing the robot on the floor.

## Speed adjustment

In the sketch, adjust these values between 0 and 255:

```cpp
const int BASE_SPEED = 130;
const int TURN_SPEED = 115;
const int SEARCH_SPEED = 105;
```

`BASE_SPEED` controls normal forward movement. `TURN_SPEED` controls steering. Start with a lower speed and increase gradually. If a motor spins in the wrong direction, swap that motor's two output wires or reverse its IN pin logic.

## How the logic works

| Left sensor | Right sensor | Robot action |
|---|---|---|
| Black line | Black line | Move forward |
| Black line | White surface | Steer left |
| White surface | Black line | Steer right |
| White surface | White surface | Stop |

This is a simple two-sensor control method. Its behaviour depends on sensor placement, track width, sensor polarity and motor direction. It may need tuning for curves and different surfaces.

## Troubleshooting

- **Robot does not move:** Check battery voltage, motor-driver wiring, common ground and motor connections.
- **Robot moves backward:** Swap the two wires of each affected motor or reverse its direction logic.
- **Robot turns the wrong way:** Check which sensor is connected to D2 and D3 and verify the motor sides.
- **Sensors behave opposite to the code:** Change `BLACK_LINE_STATE` from `LOW` to `HIGH` or vice versa.
- **Robot stops on the white surface:** This is expected when neither sensor detects the line. Check sensor height and calibration if it stops while positioned over the line.
- **Robot is unstable on turns:** Lower `BASE_SPEED`, adjust sensor spacing and tune `TURN_SPEED`.

## Limitations

This version uses two digital IR sensors and basic rule-based steering. It is intended as an educational prototype, not a production navigation system. It does not use PID control, obstacle detection or an encoder-based speed feedback system.

## Repository structure

```text
Arduino-Line-Following-Robot/
├── Line_Following_Robot/
│   └── Line_Following_Robot.ino
├── docs/
│   └── WIRING_AND_TESTING.md
├── .gitignore
└── README.md
```

## License

You may use and modify this project for learning and academic purposes.
