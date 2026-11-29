# Hardware and Connections

[Overview](../README.md) · [Full report](REPORT.md) · [Firmware guide](../firmware/README.md)

## Source and scope

The PDF identifies an Arduino Uno, HC-05 Bluetooth module, HC-SR04 ultrasonic sensors, L298N driver, two 12 V DC motors, a 12 V rechargeable pack, and an emergency-stop button. The code additionally uses a joystick and four ultrasonic channels. The photos show the exterior of the model and its joystick/sensor openings.

No circuit schematic, internal wiring photograph, driver-enable configuration, or power-distribution drawing was supplied. The tables below recover the software signal assignments; they do not establish a verified complete electrical harness.

## Code-derived pin map

| Arduino Uno pin | Original identifier | Function |
| --- | --- | --- |
| D2 | `echoPinfor` | Front ultrasonic echo input |
| D3 | `motor1pin1` | Motor channel 1, first PWM direction signal |
| D4 | `trigPinfor` | Front ultrasonic trigger output |
| D5 | `motor1pin2` | Motor channel 1, second PWM direction signal |
| D6 | `motor2pin1` | Motor channel 2, first PWM direction signal |
| D7 | `echoPinright` | Right ultrasonic echo input |
| D8 | `trigPinright` | Right ultrasonic trigger output |
| D9 | `motor2pin2` | Motor channel 2, second PWM direction signal |
| D10 | `echoPinleft` | Left ultrasonic echo input |
| D11 | `trigPinleft` | Left ultrasonic trigger output |
| D12 | `echoPinback` | Rear ultrasonic echo input |
| D13 | `trigPinback` | Rear ultrasonic trigger output |
| A0 | `joyX`, also read as literal `A0` | Joystick X axis |
| A1 | `joyY`, also read as literal `A1` | Joystick Y axis |
| Hardware serial RX/TX | `Serial` | 9600-baud commands and diagnostic output; Uno uses D0/RX and D1/TX |

`ledPin` is also assigned 13 in the global declarations but is never used. D13 is actively used as the rear trigger, so that unused declaration does not imply a separate status LED output. No pin is assigned to a joystick switch, battery measurement, or emergency-stop button.

## Reconstructed system diagram

This diagram is an editorial reconstruction from the code and report, not an extracted original schematic.

```mermaid
flowchart TD
    Bluetooth[HC-05 listed in report] <--> Serial[Uno Serial / 9600 baud]
    Joystick[Joystick] --> Analog[A0 X / A1 Y]
    Front[Front ultrasonic] <--> F[D4 trigger / D2 echo]
    Right[Right ultrasonic] <--> R[D8 trigger / D7 echo]
    Left[Left ultrasonic] <--> L[D11 trigger / D10 echo]
    Back[Rear ultrasonic] <--> B[D13 trigger / D12 echo]
    Serial --> Logic[Arduino mode and control logic]
    Analog --> Logic
    F --> Logic
    R --> Logic
    L --> Logic
    B --> Logic
    Logic --> M1[D3 and D5 / motor channel 1]
    Logic --> M2[D6 and D9 / motor channel 2]
    M1 --> Driver[L298N listed in report]
    M2 --> Driver
    Driver --> Motors[Two DC motor channels]
```

The source uses hardware `Serial`, not a separate software serial port. The HC-05 connection is inferred from that interface and the report's parts list; its actual TX/RX wiring, carrier-board voltage requirements, configuration, and pairing details are not recorded. The same serial interface also carries debug output and is used during USB interaction on an Uno, so account for the attached module when uploading or using a serial monitor.

## Motor output patterns

All movement commands use a fixed PWM value of 160. The code does not map its motor names to a verified physical left/right wheel arrangement.

| Function or command | D3 / motor1pin1 | D5 / motor1pin2 | D6 / motor2pin1 | D9 / motor2pin2 |
| --- | ---: | ---: | ---: | ---: |
| `forward()` / `F` | 160 | 0 | 160 | 0 |
| `backward1()` / manual `B` | 0 | 160 | 0 | 160 |
| `left()` / `L` | 160 | 0 | 0 | 160 |
| `right()` / `R` | 0 | 160 | 160 | 0 |
| `stop()` / manual `S` | 0 | 0 | 0 | 0 |

`backward()` begins with the reverse pattern but then performs obstacle-dependent turning/recursion; it is not equivalent to a simple reverse command. The functions `right()` and `left()` print `left` and `right` respectively. Their diagnostic strings are reversed relative to their names. Check physical steering against wheel polarity and terminal mapping rather than relying on these prints.

The source does not identify D3/D5/D6/D9 as particular L298N `IN1`–`IN4` labels, nor does it control separate `ENA`/`ENB` pins. Confirm the assembled module's input/enable wiring before interpreting the output patterns as physical wheel behavior.

## Power and mechanical details

| Item | Recorded information | Unresolved details |
| --- | --- | --- |
| Battery | Report lists a 12 V rechargeable pack | Chemistry, capacity, protection, charging, fusing, and wiring |
| Motors | Report lists two 12 V DC motors | Exact model, gearing, running/stall current, wheel connection, and payload capacity |
| Motor driver | L298N module named in report | Actual module, enable jumpers, logic supply, current/thermal margins |
| Controller and sensors | Uno and HC-SR04 named in report | Regulated rails, grounding, noise management, and physical sensor placement |
| Bluetooth module | HC-05 named in report | Carrier-board logic levels, supply requirements, pairing, and UART configuration |
| Joystick | A0/A1 used in code; visible in photos | Model, supply wiring, calibration, center values, and mounting dimensions |
| Emergency stop | Listed in budget | No switch wiring or software input is supplied |
| Body/chassis | Exterior visible in two photos | Dimensions, material specification, load rating, drive mounting, and stability |

A listed 12 V motor/battery system does not imply that the same voltage should be applied directly to logic, sensors, or joystick inputs. Select supply and interface wiring from the ratings of the actual modules; the source lacks a complete verified power plan. Motor load power must go through suitable driver/power wiring rather than Arduino GPIO.

## Bench verification sequence

These are suggested checks for a future rebuild, not tests performed during this documentation task.

1. Confirm component identities, supply ratings, driver terminals, and enable settings. Keep the model unloaded and the drive wheels lifted for initial checks.
2. Open the serial connection at 9600 baud. Confirm the startup `flag` is 0, representing manual mode.
3. With the drive isolated or lifted, check `F`, `B`, `L`, `R`, and `S` one at a time. Record actual motor polarity and physical steering direction.
4. Check each distance channel separately and confirm its front/right/left/rear mapping. Investigate missing echoes before any autonomous movement.
5. Record joystick center and endpoint readings. The source thresholds may not match the physical stick's orientation or calibration.
6. Review stop behavior and mode transitions with the model still restrained; `S` is not a universal stop across all modes, and mode switches can leave additional commands executing.
7. Resolve the [documented code issues](SOURCE_NOTES.md#known-code-issues) before treating autonomous or assisted behavior as reliable.

The supplied body photographs and compiled code provide a project record. They do not establish a design suitable for carrying a person.
