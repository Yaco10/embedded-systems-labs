# Arduino Railway Crossing State Machine

## English

This Arduino project simulates a railway crossing system with a servo barrier, traffic LEDs, an ultrasonic train sensor, a buzzer, and an emergency button.

The main idea is to use a finite state machine to coordinate different tasks that seem to happen at the same time. The program keeps checking the train sensor, the emergency button, the barrier state, the warning lights, and the buzzer without blocking the whole system with long `delay()` calls.

Tinkercad project: [Railway crossing simulation](https://www.tinkercad.com/things/29e2c2tTVUc-sistema-vias-tren/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard)

### Simulated Concurrency

An Arduino runs one instruction stream, but this project simulates concurrency by updating several tasks during each pass through `loop()`:

- The ultrasonic sensor checks if a train is close.
- The state machine decides whether the crossing is free, warning, lowering, blocked, raising, or in emergency mode.
- The servo motor moves the barrier up or down according to the current state.
- The LEDs show the crossing status.
- The buzzer beeps intermittently during alert, lowering, train passing, and emergency states.
- The emergency button can force the system into a safe state with the barrier down and the red LED on.

Using `millis()` for timing lets the buzzer and state transitions keep working while the program continues checking inputs.

### Hardware

- Arduino Uno or compatible board
- HC-SR04 ultrasonic sensor
- Servo motor
- Green LED
- Yellow LED
- Red LED
- Buzzer
- Emergency button
- Resistors, jumper wires, and breadboard

### Default Pins

| Component | Pin |
| --- | --- |
| Emergency button | 10 |
| Buzzer | 9 |
| HC-SR04 Trig | 7 |
| HC-SR04 Echo | 6 |
| Green LED | 2 |
| Yellow LED | 3 |
| Red LED | 4 |
| Servo signal | 8 |

### States

| State | Behavior |
| --- | --- |
| `FREE` | Green LED on, barrier up, waiting for a train. |
| `ALERT` | Yellow LED on, buzzer active, barrier still up. |
| `BARRIER_LOWERING` | Red LED on, buzzer active, barrier moves down. |
| `TRAIN_PASSING` | Red LED on, buzzer active, barrier remains down. |
| `BARRIER_RAISING` | Yellow LED on, barrier moves up after the train leaves. |
| `EMERGENCY` | Red LED on, buzzer active, barrier forced down. |

## Español

Este proyecto de Arduino simula un sistema de paso ferroviario con una barrera controlada por servo, LEDs de señalización, un sensor ultrasónico para detectar el tren, un buzzer y un botón de emergencia.

La idea principal es usar una máquina de estados para coordinar distintas tareas que parecen ejecutarse al mismo tiempo. El programa revisa el sensor del tren, el botón de emergencia, la posición de la barrera, las luces y el buzzer sin bloquear todo el sistema con `delay()` largos.

Proyecto en Tinkercad: [Simulación del paso ferroviario](https://www.tinkercad.com/things/29e2c2tTVUc-sistema-vias-tren/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard)

### Concurrencia Simulada

Aunque Arduino ejecuta una sola secuencia de instrucciones, este proyecto simula concurrencia actualizando varias tareas en cada vuelta de `loop()`:

- El sensor ultrasónico revisa si hay un tren cerca.
- La máquina de estados decide si el paso está libre, en alerta, bajando la barrera, con el tren pasando, subiendo la barrera o en emergencia.
- El servo sube o baja la barrera según el estado actual.
- Los LEDs muestran el estado del cruce.
- El buzzer suena de forma intermitente durante alerta, bajada de barrera, paso del tren y emergencia.
- El botón de emergencia fuerza un estado seguro con la barrera abajo y el LED rojo encendido.

El uso de `millis()` permite manejar tiempos y alternar el buzzer mientras el programa sigue leyendo entradas y actualizando salidas.
