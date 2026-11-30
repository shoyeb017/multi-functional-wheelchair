# Multi-Functional Wheelchair

An Arduino-based wheelchair model combining Bluetooth control, ultrasonic obstacle sensing, assisted driving, and joystick input in one platform.

![Wheelchair prototype with armrest joystick and ultrasonic sensor openings](assets/images/prototype-front-view.jpg)

## Overview

The model explores four ways to control a motorized mobility platform. An operator can steer through a Bluetooth app or an onboard joystick, select reactive autonomous navigation, or use an assisted mode that checks clearance before allowing movement in the requested direction.

## Features

- Bluetooth steering through single-character serial commands.
- Autonomous movement using four directional ultrasonic channels.
- Assisted driving with clearance checks for the selected direction.
- Two-axis joystick mounted on the armrest.
- Shared motor-control routines across all four modes.
- Modular configuration, sensing, motion, and control files.

## Control modes

| Mode | Selection | Behavior |
| --- | --- | --- |
| Manual | Startup; `W` / `w` returns from other modes | Direct forward, reverse, left, right, and stop commands |
| Autonomous | `U` / `u` | Reactive movement; main front threshold of 25 cm |
| Assisted | `V` / `v` | Requested direction allowed when its sensor reads at least 20 cm |
| Joystick | `X` / `x` | Analog joystick thresholds select direction or stop |

Movement commands are `F`, `B`, `L`, `R`, and `S`. The serial connection runs at **9600 baud**. Movement uses fixed PWM **160**; the joystick selects direction without proportional speed control.

`S` is handled as a manual stop and does not provide an emergency stop across every mode. See the [firmware guide](firmware/README.md#serial-commands) for command handling and mode transitions.

## System architecture

```mermaid
flowchart LR
    App[Bluetooth control app] --> BT[Bluetooth serial module]
    BT --> MCU[Arduino controller]
    Stick[Two-axis joystick] --> MCU
    Sensors[Four directional ultrasonic channels] --> MCU
    MCU --> Driver[Motor driver]
    Driver --> Motors[Left and right drive channels]
```

| Hardware | Role |
| --- | --- |
| Arduino Uno | Control and sensor processing |
| Bluetooth serial module | Wireless commands |
| Four ultrasonic channels | Directional distance measurements |
| Two-axis joystick | Local control |
| Dual-channel motor driver and DC motors | Movement |
| Battery pack and custom chassis | Power and mechanical platform |

The [hardware guide](docs/HARDWARE.md) provides the pin map and connection details.

## Getting started

1. Open [multi_functional_wheelchair.ino](firmware/multi_functional_wheelchair/multi_functional_wheelchair.ino) in Arduino IDE.
2. Keep the supporting `.ino` tabs and `WheelchairConfig.h` in the same folder.
3. Select **Arduino Uno** and verify. No external Arduino library is required.
4. Review the hardware connections and control behavior before uploading to the model.

```sh
arduino-cli compile --fqbn arduino:avr:uno firmware/multi_functional_wheelchair
```

## Prototype details

![Top view of the wheelchair model, joystick, and sensor positions](assets/images/prototype-top-view.jpg)

This is a bench-scale mobility prototype. Load capacity, passenger use, stopping distance, and collision-prevention performance have not been validated. Blocking routines, recursive reversing, and command latching limit responsiveness. The firmware does not implement battery monitoring, adjustable speed, or a dedicated emergency-stop input.

## Documentation

| Guide | Contents |
| --- | --- |
| [Project details](docs/REPORT.md) | Design, operating modes, components, photographs, and limitations |
| [Hardware](docs/HARDWARE.md) | Pin map, motor outputs, and system connections |
| [Firmware](firmware/README.md) | Commands, thresholds, joystick behavior, and build instructions |
| [Validation](docs/VALIDATION.md) | Compilation results and verification scope |

## Repository structure

```text
assets/images/                          Prototype photos and diagrams
docs/                                   Design and hardware documentation
firmware/multi_functional_wheelchair/    Main sketch and supporting tabs
firmware/README.md                      Firmware setup and control guide
```
