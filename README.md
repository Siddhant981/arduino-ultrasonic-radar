# Arduino Ultrasonic Radar

A servo-scanned distance-measurement project using an Arduino Uno, an HC-SR04 ultrasonic sensor, and an SG90 servo. The project was developed and demonstrated in Tinkercad simulation.

## What it demonstrates

- Sweeping a distance sensor across a 0°–180° range.
- Measuring distance from ultrasonic echo time.
- Reporting angle and distance over serial at 9600 baud.
- Lighting an LED when a valid measurement is within 100 cm.
- Handling missing echoes with a finite timeout instead of waiting indefinitely.

## Hardware and pins

| Component | Arduino pin |
|---|---:|
| HC-SR04 TRIG | D10 |
| HC-SR04 ECHO | D8 |
| SG90 signal | D9 |
| Alert LED | D11 |

Power and ground connections must follow the component specifications and the circuit diagram in this repository.

## Measurement logic

The sketch sends a short trigger pulse and measures the echo pulse duration. Distance is calculated using:

`distance_cm = echo_time_us × 0.0343 / 2`

A 30 ms echo timeout is used. A timeout is reported as **No echo** and is not treated as a zero-centimetre reading.

## Run

1. Open `arduino_ultrasonic_radar.ino` in the Arduino IDE.
2. Select Arduino Uno and the connected serial port (or use the Tinkercad circuit).
3. Confirm the wiring against the pin table.
4. Upload or start the simulation.
5. Open the Serial Monitor at **9600 baud** to inspect angle and distance readings.

## Validation and scope

- **Environment:** Tinkercad simulation.
- **Physical hardware validation:** not claimed by this repository.
- **Sensor:** one ultrasonic range sensor; this is a scanning range demonstrator, not a complete radar or mapping system.

## Current limitations

- Servo positioning and ultrasonic readings are affected by timing and sensor characteristics.
- The scan is sequential; it does not produce a calibrated point cloud.
- No filtering, confidence estimate, or angular resolution analysis is implemented.
- A timeout indicates that no usable echo was received; it does not prove that the space is empty.

## Possible next steps

- Add a serial-data visualizer.
- Compare filtered and unfiltered measurements.
- Record repeatability at known distances.
- Add a documented calibration procedure.
