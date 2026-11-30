# Multi-Functional Wheelchair — Design and Operation

An Arduino-based mobility model with Bluetooth steering, ultrasonic sensing, assisted driving, and joystick input. This guide describes the platform, control modes, hardware, firmware structure, and validation limits.

## Contents

- [Introduction](#introduction)
- [Project objectives](#project-objectives)
- [Control modes](#control-modes)
- [Components and estimated cost](#components-and-estimated-cost)
- [Control flowchart](#control-flowchart)
- [Prototype photographs](#prototype-photographs)
- [Implemented architecture](#implemented-architecture)
- [Working mechanism](#working-mechanism)
- [Code organization](#code-organization)
- [Results and limitations](#results-and-limitations)
- [Future development](#future-development)
- [Conclusion](#conclusion)

## Introduction

The project explores a small wheelchair model that combines user-directed driving with obstacle sensing. Its motivation is to demonstrate several control methods within one mobility platform: wireless manual commands, autonomous reactions to nearby obstacles, and assisted control that considers both user input and sensor readings.

An Arduino Uno processes the controls and drives two motor channels. Bluetooth communication and ultrasonic ranging provide the wireless and distance interfaces. A two-axis joystick on the armrest provides local input.

The platform explores multiple control methods for mobility assistance. Load capacity, passenger suitability, and collision-prevention performance have not been validated.

## Project objectives

The project objectives are:

- Build a functional model controlled manually from a Bluetooth device.
- Explore autonomous movement and obstacle avoidance.
- Combine manual driving with obstacle-related assistance in a mixed mode.
- Improve usability through proposed speed adjustment, battery monitoring, and an emergency-stop function.

The first three objectives have corresponding routines in the code, with differences described below. User-adjustable speed, battery monitoring, and a dedicated emergency-stop input are absent from the current implementation.

## Control modes

### Manual mode

Bluetooth commands select forward, reverse, left, right, or stop. Movement uses fixed PWM 160. Serial messages provide diagnostics without measured-speed feedback.

### Autonomous mode

Four ultrasonic readings drive a reactive obstacle-response routine. The model moves forward when the front reading is at least 25 cm; otherwise, clearance determines a turn or reverse response. No route, map, or waypoint list is stored.

### Assisted mode

The active `safety()` routine checks the sensor for the requested direction. It permits movement when that reading is at least 20 cm and stops otherwise. It does not select an autonomous detour.

### Joystick mode

Analog readings on A0/A1 select directions using fixed thresholds. This mode uses the shared motor functions without ultrasonic clearance gating or proportional speed control.

## Components and estimated cost

The following table records the estimated component budget in Bangladeshi taka (Tk). It is a historical estimate and may differ from the assembled configuration.

| Component | Specification | Budget quantity | Estimated unit cost (Tk) | Estimated line cost (Tk) |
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

## Control flowchart

![Three-mode concept flowchart](../assets/images/original-flowchart.jpeg)

The flowchart shows initialization, waiting for Bluetooth, starting in manual mode, receiving a mode-switch command, and branching into manual, autonomous, or safety mode. It then checks for an end command and either repeats or shuts down.

Within the autonomous branch it shows movement in a predefined direction, obstacle checking, a turn when necessary, and continuing forward. In safety mode it shows a movement command, obstacle checking, a temporary autonomous turn, and a return to safety mode.

This concept diagram covers three modes. The current firmware also includes joystick control. It starts in manual mode without waiting for a confirmed Bluetooth connection and does not implement the diagram’s shutdown command, predefined route, or assisted-mode detour.

## Prototype photographs

The photographs show the assembled model and its external controls.

### Front view

![Front view of the wheelchair model and its sensor openings](../assets/images/prototype-front-view.jpg)

The model has a white chair-shaped body, an armrest joystick, and visible ultrasonic sensor openings around the lower body. Internal wiring and motor specifications cannot be established from this view.

### Higher view

![Higher view of the prototype seat, armrests, joystick, and lower body](../assets/images/prototype-top-view.jpg)

This angle shows the seat, backrest, armrest-mounted joystick, and lower sensor openings.

## Implemented architecture

The following logical diagram shows the input interfaces and motor-control path.

```mermaid
flowchart LR
    App[Bluetooth controller app] --> BT[Bluetooth module]
    BT <--> UART[Uno hardware Serial at 9600 baud]
    Joy[Joystick X and Y] --> ADC[Uno A0 and A1]
    Sonar[Front / right / left / rear ultrasonic pairs] <--> GPIO[Uno trigger and echo pins]
    UART --> Controller[Mode and motion logic]
    ADC --> Controller
    GPIO --> Controller
    Controller --> PWM[D3 / D5 / D6 / D9 motor signals]
    PWM --> Driver[Motor driver]
    Driver --> Motors[Two motor channels]
```

The design identifies HC-05 Bluetooth and L298N motor-driver modules. Exact module wiring, enables, motor terminal assignments, and power distribution still need verification. See [HARDWARE.md](HARDWARE.md).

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

The [main sketch](../firmware/multi_functional_wheelchair/multi_functional_wheelchair.ino) groups configuration and 20 functions into:

| File | Contents |
| --- | --- |
| [multi_functional_wheelchair.ino](../firmware/multi_functional_wheelchair/multi_functional_wheelchair.ino) | `setup()` and `loop()` |
| [WheelchairConfig.h](../firmware/multi_functional_wheelchair/WheelchairConfig.h) | Original pin assignments, state variables, and declarations |
| [Sensors.ino](../firmware/multi_functional_wheelchair/Sensors.ino) | Four ultrasonic ranging functions |
| [Motion.ino](../firmware/multi_functional_wheelchair/Motion.ino) | Motor movement and stop functions |
| [SerialControl.ino](../firmware/multi_functional_wheelchair/SerialControl.ino) | Manual command handling and mode-switch helpers |
| [Modes.ino](../firmware/multi_functional_wheelchair/Modes.ino) | Autonomous, assisted, alternate assisted, and joystick routines |

The firmware separates configuration, sensing, motor outputs, serial handling, and operating modes. The alternate `safety1()` routine is unused. Current control limitations are described below.

## Results and limitations

The photographs record a constructed model. The sketch builds for Arduino Uno and contains four control modes. These facts do not establish reliable obstacle avoidance, passenger suitability, or the report's broader safety claims.

Navigation accuracy, stopping distance, runtime, load capacity, and wireless reliability have not been quantified. Current implementation limits include:

- Fixed PWM movement with no speed command, encoder feedback, or battery monitor.
- A recursive reverse helper and long blocking operations.
- No global emergency-stop handler or dedicated button input.
- No watchdog for lost Bluetooth commands.
- Serial input consumed in multiple helper routines, including a path that can overwrite the last command after the receive buffer is drained.
- Mode changes that can leave the current iteration issuing additional motion commands.
- Reversed left/right diagnostic strings relative to the motor function names.
- Four sensors in code versus two in the budget.
- Assisted-mode behavior that differs from the published flowchart.

The [implementation notes](SOURCE_NOTES.md#known-code-issues) describe the control issues in detail.

## Future development

Future work could include implementing the missing speed interface and battery monitor, defining a bounded obstacle-response state machine, making stop/mode changes consistent, validating sensor readings and timeouts, documenting a verified wiring diagram, and measuring behavior on the model.

These capabilities remain future work. The hardware and control design would require separate engineering and validation before considering any use beyond the bench-scale prototype.

## Conclusion

The model brings Bluetooth commands, ultrasonic measurements, and joystick input together through shared motor-control routines. It demonstrates four control modes while leaving response timing, stopping behavior, sensing reliability, and passenger-use suitability for further engineering and validation.

[Back to project overview](../README.md)
