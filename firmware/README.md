# Wheelchair Firmware

## Included sketches

| Folder | Purpose |
| --- | --- |
| [original_testing](original_testing/original_testing.ino) | Byte-identical copy of supplied `testing.ino`; filename changed to match the folder |
| [multi_functional_wheelchair](multi_functional_wheelchair/multi_functional_wheelchair.ino) | Same global declarations and function bodies, organized into Arduino tabs |

The organized edition preserves the original behavior and known issues. It changes file grouping, indentation, and adds provenance comments and a configuration-header include. It does not add features or repair motion/sensor logic.

## Build and upload

The verified target is **Arduino Uno**, using **Arduino AVR Boards**. No external library is required; the sketch uses standard Arduino serial, timing, GPIO, analog input, and PWM functions.

1. Open `multi_functional_wheelchair/multi_functional_wheelchair.ino` in Arduino IDE.
2. Keep every `.ino` file and `WheelchairConfig.h` in the same sketch folder. The IDE compiles them together.
3. Select **Arduino Uno** and choose **Verify**.
4. Before upload, review the [pin map](../docs/HARDWARE.md#code-derived-pin-map), actual power wiring, and [known issues](../docs/SOURCE_NOTES.md#known-code-issues). Select the board's actual port when uploading.

From the project directory, these Arduino CLI commands compile the two editions:

```sh
arduino-cli compile --fqbn arduino:avr:uno --warnings all firmware/original_testing
arduino-cli compile --fqbn arduino:avr:uno --warnings all firmware/multi_functional_wheelchair
```

Both compiled successfully using Arduino CLI 1.6.0 and Arduino AVR Boards 1.8.8. [VALIDATION.md](../docs/VALIDATION.md) records the output and limits. No board was connected or flashed during conversion.

## Organized source layout

| File | Functions / declarations |
| --- | --- |
| [multi_functional_wheelchair.ino](multi_functional_wheelchair/multi_functional_wheelchair.ino) | `setup()`, `loop()` |
| [WheelchairConfig.h](multi_functional_wheelchair/WheelchairConfig.h) | Original pins, `bt`, `flag`, and echo-duration variables |
| [Sensors.ino](multi_functional_wheelchair/Sensors.ino) | `distancef()`, `distancer()`, `distancel()`, `distanceb()` |
| [Motion.ino](multi_functional_wheelchair/Motion.ino) | `right()`, `left()`, `forward()`, `backward1()`, `backward()`, `stop()` |
| [SerialControl.ino](multi_functional_wheelchair/SerialControl.ino) | `check()`, `control()`, `check2()`, `check1()` |
| [Modes.ino](multi_functional_wheelchair/Modes.ino) | `obstacleAvoidance()`, `safety()`, `safety1()`, `joystickControl()` |

`safety1()` is an alternate routine retained from the supplied file but is not called by the active `loop()`. It is not a fifth selectable mode.

## Serial commands

The program starts `Serial` at **9600 baud**. Commands are individual characters. Use **no line ending** when testing with a serial monitor: newline/carriage-return characters are not filtered and can overwrite the stored command in mode-switch helpers.

| Character | Meaning | Where it is handled |
| --- | --- | --- |
| `F` | Forward | Manual; direction request in assisted mode |
| `B` | Reverse | Manual; direction request in assisted mode |
| `L` | Source `left()` pattern | Manual; direction request in assisted mode |
| `R` | Source `right()` pattern | Manual; direction request in assisted mode |
| `S` | Stop | Explicit command in manual mode; assisted mode's default branch also stops when `bt` is `S` |
| `W` / `w` | Return to manual, `flag = 0` | Helpers in autonomous, assisted, and joystick modes; manual mode already starts at 0 |
| `U` / `u` | Autonomous, `flag = 1` | Manual handler; assisted/joystick mode-switch helpers |
| `V` / `v` | Assisted, `flag = 2` | Manual handler; autonomous/joystick mode-switch helpers |
| `X` / `x` | Joystick, `flag = 3` | Manual handler; autonomous/assisted mode-switch helpers |

Movement commands are uppercase only. Mode letters accept either case. Unknown bytes do not stop manual movement; in assisted mode they generally fall through to stop, while autonomous/joystick movement is driven by the mode logic.

`S` is not a global emergency stop. In autonomous mode, its byte can be consumed without stopping the obstacle routine; in joystick mode, movement continues to depend on stick readings. Returning to manual with `W` does not itself call `stop()`. Blocking operations and commands later in the current iteration can also delay a mode transition's effect.

## Modes and thresholds

| Flag | Routine | Main decision |
| --- | --- | --- |
| 0 | `control()` | Direct single-character commands; no obstacle gating |
| 1 | `obstacleAvoidance()` | Front `< 25` cm triggers a stop/turn/reverse decision; otherwise forward |
| 2 | `safety()` | Requested direction moves only when its corresponding reading is `>= 20` cm |
| 3 | `joystickControl()` | A0/A1 analog thresholds; no ultrasonic gate |

The autonomous side decisions use strict `> 25` / `< 25` comparisons, so exact 25 cm cases do not always select a new maneuver. The recursive `backward()` helper uses a separate 20 cm threshold. These boundary conditions are retained.

All movement uses `analogWrite(..., 160)` on active direction pins and zero on the others. This is a PWM command value, not a measured physical speed. There is no serial speed-setting command.

### Joystick decision order

| Priority | Condition | Output |
| --- | --- | --- |
| 1 | X and Y both `< 10`, or both `> 700` | Stop |
| 2 | Y `> 700` | Forward |
| 3 | Y `< 100` | Reverse via `backward1()` |
| 4 | X `< 100` | `left()` |
| 5 | X `> 700` | `right()` |
| 6 | All other values | Stop |

This is the exact branch order, including its corner cases. The `threshold = 100` local variable is unused; the conditions use literal numbers. The stick has no proportional speed control or switch input in this sketch.

## Diagnostics and limitations

The program echoes received bytes, prints the mode flag, reports distances in autonomous mode, and reports joystick raw values in joystick mode. `left()` prints `right` and `right()` prints `left`; their original strings are preserved. There is no measured-speed feedback or mobile-app source in the supplied project.

Review [SOURCE_NOTES.md](../docs/SOURCE_NOTES.md#known-code-issues) before extending the firmware. Important areas include echo-duration types/timeouts, recursive reversing, multi-reader serial handling, command latching, missing stop guarantees on mode changes, and the difference between the report's assisted detour and the implemented distance gate.
