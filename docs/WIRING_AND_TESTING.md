# Wiring and Testing Notes

## Before powering the robot

- Confirm the battery voltage is suitable for the motors and L298N module.
- Check that motor wires are not shorted.
- Connect Arduino GND, L298N GND and battery negative together.
- Keep the robot's wheels off the ground during the first motor test.
- Do not connect the motor battery directly to the Arduino 5V pin.

## First test

1. Upload the sketch with the Arduino connected by USB.
2. Keep the wheels lifted.
3. Put a black object under both sensors and then a white object under both sensors.
4. If the robot does not respond as expected, check the sensor output polarity and update `BLACK_LINE_STATE`.
5. Confirm both wheels rotate forward when the robot is instructed to move forward.
6. Place the robot on a simple straight black line over a white surface.
7. Start with low motor speed and increase gradually.

## Sensor placement

Mount the two sensors near the front of the chassis, on either side of the line. Keep them at equal height and close enough that they can detect the track consistently. The best distance depends on the sensor module and line width.

## Note about the example sketch

The sketch stops when both sensors lose the line. This avoids making an uncontrolled turn, but it means the robot may not recover automatically if it overshoots a sharp curve. A later version could add last-turn memory or PID control.
