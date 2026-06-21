# Arduino State Machine Lab

This Arduino example models a railway barrier using a finite state machine.

The goal of the exercise is to show how state machines can coordinate several actions at the same time without using blocking delays. In this simulation, the ultrasonic sensor detects a train, the LEDs represent the traffic signal, and the servo motor represents the crossing barrier.

Even though an Arduino runs one instruction stream, the program feels concurrent because every loop checks the current state, updates the outputs, and decides whether the system should move to the next state. The `millis()` timer allows the alert, lowering, passing, and raising phases to progress while the main loop keeps running.

## Hardware

- Arduino Uno or compatible board
- HC-SR04 ultrasonic sensor
- Servo motor
- Green LED
- Yellow LED
- Red LED
- Resistors for the LEDs
- Jumper wires and breadboard

## Default Pins

| Component | Pin |
| --- | --- |
| HC-SR04 Trig | 9 |
| HC-SR04 Echo | 10 |
| Green LED | 2 |
| Yellow LED | 3 |
| Red LED | 4 |
| Servo signal | 6 |

## States

| State | Behavior |
| --- | --- |
| `LIBRE` | Green LED on, barrier up, waiting for a train. |
| `ALERTA` | Yellow LED on, barrier still up, warning before closing. |
| `BARRERA_BAJANDO` | Red LED on, barrier moves down. |
| `TREN_PASANDO` | Red LED on, barrier remains down while the train is detected. |
| `BARRERA_SUBIENDO` | Red LED on, barrier moves back up after the train leaves. |

## How It Demonstrates Simulated Concurrency

The sketch separates the system into states instead of writing one long sequence of `delay()` calls. This makes the lights, sensor reading, barrier position, and timing logic appear to run together.

Each pass through `loop()` does three things:

1. Reads the distance sensor.
2. Applies the outputs required by the current state.
3. Checks whether time or sensor conditions require a state transition.

This structure is useful in embedded systems because it keeps the program responsive while multiple actions are being coordinated.
