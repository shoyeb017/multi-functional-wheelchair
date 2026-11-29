# Multi-Functional Wheelchair Prototype — Project Report

![MIST emblem from the report cover](../assets/images/mist-emblem.png)

**Military Institute of Science and Technology (MIST)**  
**Course:** CSE 306 — Microprocessors, Micro-Controllers and Assembly Language Sessional  
**Group:** B-6  
**Report date:** 21 May 2024

This Markdown edition covers the entire [six-page report](original-report.pdf), the separately supplied Arduino sketch, and both project photographs. Reported design intentions are distinguished from what is present in the source code. Every image from the PDF and both supplied photographs are embedded below.

## Contents

- [Team](#team)
- [Introduction](#introduction)
- [Project objectives](#project-objectives)
- [Reported functionalities](#reported-functionalities)
- [Components and estimated cost](#components-and-estimated-cost)
- [Original flowchart](#original-flowchart)
- [Prototype photographs](#prototype-photographs)
- [Implemented architecture](#implemented-architecture)
- [Working mechanism](#working-mechanism)
- [Code organization](#code-organization)
- [Results and limitations](#results-and-limitations)
- [Future development](#future-development)
- [Conclusion](#conclusion)
- [Source material](#source-material)

## Team

| Member | Student ID |
| --- | --- |
| Md. Sifat Bin Asad | 202214061 |
| Mozahidul Haque Shoyeb | 202214071 |
| Ramisa Rahman | 202214081 |
| Shayla Mostafiz Samara | 202214099 |

The supplied report names the members but does not assign individual contribution roles.

*Source: PDF page 1.*

## Introduction

The project explores a small wheelchair model that combines user-directed driving with obstacle sensing. Its motivation is to demonstrate several control methods within one mobility platform: wireless manual commands, autonomous reactions to nearby obstacles, and assisted control that considers both user input and sensor readings.

An Arduino Uno processes the controls and drives two motor channels. The report identifies Bluetooth communication and ultrasonic ranging as the main interfaces. The separately supplied code also implements a two-axis joystick, visible on the armrest in the project photographs.

The source report presents the project as a way to investigate greater independence and convenience. The supplied material does not establish load capacity, passenger suitability, or verified collision prevention.

*Source: PDF page 2; `testing.ino`; supplied photographs.*

## Project objectives

The report lists these objectives:

- Build a functional model controlled manually from a Bluetooth device.
- Explore autonomous movement and obstacle avoidance.
- Combine manual driving with obstacle-related assistance in a mixed mode.
- Improve usability through proposed speed adjustment, battery monitoring, and an emergency-stop function.

The first three objectives have corresponding routines in the code, with differences described below. User-adjustable speed, battery monitoring, and a dedicated emergency-stop input are absent from the supplied implementation.

*Source: PDF page 2.*

## Reported functionalities

### Manual mode

The report describes forward, backward, left, and right commands from a Bluetooth application, along with user-adjustable speed and feedback about motion. In the implementation, manual mode accepts single-character serial commands and uses a fixed movement PWM value of 160. Serial messages provide diagnostics and direction strings, but the program does not measure speed or implement a structured application-feedback protocol.

### Autonomous mode

The report describes a predefined path and dynamic adjustment around obstacles. The code implements reactive obstacle avoidance: it reads four distances, moves forward when the front reading is at least 25 cm, and otherwise selects a turn or reverse routine based on clearance. There is no stored route, map, waypoint list, or path-planning algorithm.

### Mixed or safety mode

The report describes temporarily switching to autonomous avoidance when an obstacle blocks a manually requested movement, followed by a return to manual control. The active `safety()` routine instead checks the distance for the requested direction and either issues that motion or stops. It does not call `obstacleAvoidance()` to make a detour.

### Additional reported features

The report lists speed adjustment and an emergency-stop button. The components budget also includes an emergency-stop button. No button pin or button-reading logic appears in the sketch. `S` stops the motors in manual mode, but it is not a global emergency-stop command across all four modes.

### Joystick extension in the code

The supplied sketch includes a fourth mode that reads A0 and A1. This mode is not described in the PDF's mode sections or flowchart. It selects directions using analog thresholds and calls the same motor functions as the other modes; it does not check ultrasonic clearance before movement.

*Source: PDF pages 3–4; code functions `control()`, `obstacleAvoidance()`, `safety()`, and `joystickControl()`.*

## Components and estimated cost

The following table reproduces the report's estimated budget in Bangladeshi taka, denoted `tk` in the PDF. It is a historical project estimate, not a current price list or a confirmed as-built bill of materials.

| Component | Specification in report | Budget quantity | Estimated unit cost (Tk) | Estimated line cost (Tk) |
| --- | --- | ---: | ---: | ---: |
| Arduino Uno | ATmega328P-based microcontroller board | 1 | 1,100 | 1,100 |
| Bluetooth module | HC-05 serial Bluetooth module | 1 | 350 | 350 |
| Ultrasonic sensors | HC-SR04 distance modules | 2 | 100 | 200 |
| Motor driver | L298N dual H-bridge module | One budget allocation | 200 | 200 |
| DC motors | Listed as 12 V motors with sufficient torque | 2 | 1,200 | 2,400 |
| Battery pack | 12 V rechargeable pack | 1 | 2,000 | 2,000 |
| Emergency-stop button | Large, easy-to-press button | 1 | 100 | 100 |
| **Reported total** | | | | **6,350** |

The listed line costs sum to **6,350 Tk**, matching the printed total.

The implementation defines **four** ultrasonic trigger/echo pairs, while the budget prices only **two** sensors. The joystick used in the code and shown in the photos has no budget line. Chassis/body materials, wheels, wiring, regulators, and mounting costs are not itemized. The emergency-stop button is budgeted but has no corresponding software input. These differences are retained as source gaps rather than silently changing the original estimate.

*Source: PDF page 4; code pin declarations.*

## Original flowchart

![Original flowchart from PDF page 5](../assets/images/original-flowchart.jpeg)

The flowchart shows initialization, waiting for Bluetooth, starting in manual mode, receiving a mode-switch command, and branching into manual, autonomous, or safety mode. It then checks for an end command and either repeats or shuts down.

Within the autonomous branch it shows movement in a predefined direction, obstacle checking, a turn when necessary, and continuing forward. In safety mode it shows a movement command, obstacle checking, a temporary autonomous turn, and a return to safety mode.

This is the original design diagram. The code starts serial communication and enters manual mode but does not wait for a confirmed Bluetooth connection. It has no explicit end/shutdown command, predefined route, or automatic safety-mode detour. Joystick mode exists only in the supplied sketch.

## Prototype photographs

Both photographs were supplied separately from the PDF and are included without resizing or editing the original files.

### Front view

![Front view of the wheelchair model and its sensor openings](../assets/images/prototype-front-view.jpg)

Original filename: `IMG20240914205430.jpg`. The model has a white chair-shaped body, an armrest joystick, and visible ultrasonic sensor openings around the lower body. Internal wiring and motor specifications cannot be established from this view.

### Higher view

![Higher view of the prototype seat, armrests, joystick, and lower body](../assets/images/prototype-top-view.jpg)

Original filename: `IMG20240914205426.jpg`. This angle shows the seat, backrest, armrest-mounted joystick, and lower sensor openings. The filenames are retained in the asset manifest for provenance; they are not used to establish the date or conditions of a performance test.

## Implemented architecture

The following diagram is an editorial reconstruction from the code and component list. No original circuit or system diagram was supplied.

```mermaid
flowchart LR
    App[Bluetooth controller app] --> BT[HC-05 from report]
    BT <--> UART[Uno hardware Serial at 9600 baud]
    Joy[Joystick X and Y] --> ADC[Uno A0 and A1]
    Sonar[Front / right / left / rear ultrasonic pairs] <--> GPIO[Uno trigger and echo pins]
    UART --> Controller[Mode and motion logic]
    ADC --> Controller
    GPIO --> Controller
    Controller --> PWM[D3 / D5 / D6 / D9 motor signals]
    PWM --> Driver[L298N from report]
    Driver --> Motors[Two motor channels]
```

The HC-05 and L298N names come from the report. The pin assignments, baud rate, four ranging channels, joystick inputs, and four PWM outputs come from the code. The exact Bluetooth wiring, module enable settings, motor terminal assignments, and power distribution remain unverified. See [HARDWARE.md](HARDWARE.md).

## Working mechanism

### Startup and mode dispatch

The program starts `Serial` at 9600 baud, configures trigger pins as outputs and echo pins as inputs, configures four motor pins as outputs, and enables the two analog joystick inputs. Global `flag` starts at 0.

The main loop prints the mode flag and dispatches to the corresponding function:

```cpp
if (flag == 0) control();
if (flag == 1) obstacleAvoidance();
if (flag == 2) safety();
if (flag == 3) joystickControl();
```

These are four separate `if` statements. If a routine changes the flag, a later mode can execute in the same outer-loop pass. Mode changes do not themselves issue a motor-stop command.

### Ultrasonic measurement

Each of `distancef()`, `distancer()`, `distancel()`, and `distanceb()` sends a low/high/low trigger pulse, with a 10 μs high interval, and uses `pulseIn()` to measure the echo. The code returns `(duration / 2) / 29.1` as an integer distance in nominal centimeters.

The duration variables are signed `int`, although `pulseIn()` returns an `unsigned long`. This can lose information on the selected Uno target. No explicit timeout argument is supplied. In the AVR core used for validation, the default timeout is 1,000,000 μs; sequential missing echoes can therefore delay a full four-sensor read by roughly four seconds before other work. That figure is a code/toolchain-derived bound, not a measured response time.

### Manual control

The uppercase commands `F`, `B`, `L`, and `R` set motor patterns, and `S` sets all four outputs to zero. `U/u`, `V/v`, and `X/x` select the other modes. There is no link-loss timeout; the last motor command persists until another path changes the outputs.

### Autonomous control

The routine repeatedly reads front, right, left, and rear distances. If front distance is at least 25 cm, it commands forward motion. Otherwise it stops, waits 500 ms, and prefers a left turn when left distance is greater than 25 cm. If the left side does not qualify and the right is greater than 25 cm, it turns right. Each selected turn is followed by 750 ms of delay.

If both sides are below 25 cm and the rear is greater than 25 cm, it calls `backward()`. That helper reverses for 500 ms and then makes a separate decision using **20 cm** side/rear thresholds, preferring a left turn, then right, or recursively calling itself. A turn within that helper lasts 1300 ms. Its rear-clearance guard is commented out, so the helper starts reversing before obtaining fresh rear readings.

Repeated serial polling is interleaved with the operations, but blocking delays, echo waits, and recursive reverse handling still limit responsiveness. The helper's recursive calls are not a bounded navigation strategy.

### Assisted control

The active `safety()` routine uses a nominal 100 ms measurement gate. It reads all four distances and allows the requested direction when its corresponding reading is at least 20 cm; otherwise it stops. The actual cycle can exceed 100 ms because of sensor waits and serial operations. It does not implement the report's detour-and-return behavior.

### Joystick control

Joystick mode reads A0 as X and A1 as Y. A special check stops when both values are below 10 or both are above 700. It then prioritizes Y: above 700 means forward and below 100 means reverse. If neither Y condition holds, X below 100 selects left and X above 700 selects right; all other values stop. There is a 100 ms delay per invocation. These are raw source thresholds, not a calibrated deadband or proportional speed controller.

## Code organization

The [original sketch](../firmware/original_testing/original_testing.ino) is a byte-identical copy of `testing.ino`. Only its filename changes to match its containing Arduino sketch folder.

The organized edition groups the same global declarations and all 20 functions into:

| File | Contents |
| --- | --- |
| [multi_functional_wheelchair.ino](../firmware/multi_functional_wheelchair/multi_functional_wheelchair.ino) | `setup()` and `loop()` |
| [WheelchairConfig.h](../firmware/multi_functional_wheelchair/WheelchairConfig.h) | Original pin assignments, state variables, and declarations |
| [Sensors.ino](../firmware/multi_functional_wheelchair/Sensors.ino) | Four ultrasonic ranging functions |
| [Motion.ino](../firmware/multi_functional_wheelchair/Motion.ino) | Motor movement and stop functions |
| [SerialControl.ino](../firmware/multi_functional_wheelchair/SerialControl.ino) | Manual command handling and mode-switch helpers |
| [Modes.ino](../firmware/multi_functional_wheelchair/Modes.ino) | Autonomous, assisted, alternate assisted, and joystick routines |

Formatting and file grouping improve readability. The original statements, function names, comments, pin values, thresholds, and control behavior are retained, including the unused `safety1()` routine and known issues. This documentation conversion does not claim to repair or validate the driving logic.

## Results and limitations

The photographs record a constructed model. The sketch builds for Arduino Uno and contains four control modes. These facts do not establish reliable obstacle avoidance, passenger suitability, or the report's broader safety claims.

The supplied material contains no measured navigation accuracy, obstacle-detection range tests, stopping-distance results, battery-runtime measurements, load tests, wireless-link tests, or user study. Known implementation limits include:

- Fixed PWM movement with no speed command, encoder feedback, or battery monitor.
- A recursive reverse helper and long blocking operations.
- No global emergency-stop handler or dedicated button input.
- No watchdog for lost Bluetooth commands.
- Serial input consumed in multiple helper routines, including a path that can overwrite the last command after the receive buffer is drained.
- Mode changes that can leave the current iteration issuing additional motion commands.
- Reversed left/right diagnostic strings relative to the motor function names.
- Four sensors in code versus two in the budget.
- Assisted-mode behavior that differs from the published flowchart.

The detailed [source audit](SOURCE_NOTES.md#known-code-issues) records these issues so future development can distinguish the original project record from later corrections.

## Future development

The report calls for refinements in performance and usability. Based on the supplied objectives and implementation gaps, future work could include implementing the missing speed interface and battery monitor, defining a bounded obstacle-response state machine, making stop/mode changes consistent, validating sensor readings and timeouts, documenting a verified wiring diagram, and measuring behavior on the model.

These are future tasks, not features added during this conversion. The hardware and control design would require separate engineering and validation before considering any use beyond the bench-scale prototype.

## Conclusion

The project records an Arduino-based model that combines wireless commands, ultrasonic measurements, and joystick input with two motor-control channels. Its report describes a broader intended mobility system, while the provided sketch captures a more limited experimental implementation. Preserving the PDF, photos, original code, and readable code organization provides a clear foundation for understanding and extending that work.

## Source material

- [Original six-page report](original-report.pdf): `MMA_project_proposal_report.pdf`.
- [Original sketch copy](../firmware/original_testing/original_testing.ino): supplied as `testing.ino`.
- Two original JPEGs listed in the [asset manifest](asset-manifest.json).

The report contains no external bibliography. No additional project images, original circuit drawings, mobile application source, or test results were supplied.

[Back to project overview](../README.md)
