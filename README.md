# Multi-Functional Wheelchair Prototype

An Arduino Uno mobility prototype with Bluetooth command control, ultrasonic obstacle sensing, an assisted driving mode, and a joystick mounted on the model's armrest.

![Wheelchair model with a joystick and ultrasonic sensor openings](assets/images/prototype-front-view.jpg)

**Group B-6 · Military Institute of Science and Technology (MIST)**  
**CSE 306:** Microprocessors, Micro-Controllers and Assembly Language Sessional  
**Report date:** 21 May 2024

## Explore the project

| Resource | Contents |
| --- | --- |
| [Full Markdown report](docs/REPORT.md) | All report sections, original flowchart and emblem, both supplied photographs, component budget, and implementation analysis |
| [Hardware and connections](docs/HARDWARE.md) | Complete code-derived pin map, motor output patterns, system diagram, and unresolved wiring details |
| [Firmware guide](firmware/README.md) | Four modes, serial commands, joystick thresholds, build instructions, and source-file layout |
| [Organized Arduino sketch](firmware/multi_functional_wheelchair/multi_functional_wheelchair.ino) | Original program grouped into setup/loop, sensor, motion, mode, and serial-control tabs |
| [Original Arduino sketch](firmware/original_testing/original_testing.ino) | Byte-for-byte copy of the supplied `testing.ino`, renamed to match its sketch folder |
| [Original PDF](docs/original-report.pdf) | Unmodified six-page report |
| [Source notes](docs/SOURCE_NOTES.md) | Source inventory, page coverage, feature discrepancies, and known code issues |
| [Validation](docs/VALIDATION.md) | Uno compilation, source-preservation checks, image checks, and local-link checks |

## Control modes

| Mode | Selection | Implemented behavior |
| --- | --- | --- |
| Manual | Startup; `W`/`w` returns from another mode | `F`, `B`, `L`, `R`, and `S` control motion directly over the serial connection |
| Autonomous | `U` / `u` | Four ultrasonic readings guide a forward/turn/reverse routine using a 25 cm front threshold |
| Assisted, called “safety” in the code | `V` / `v` | The selected direction is allowed only when its corresponding reading is at least 20 cm |
| Joystick | `X` / `x` | Analog values on A0/A1 select forward, reverse, left, right, or stop |

The source uses a fixed PWM value of **160** for movement. The report describes adjustable speed, battery monitoring as an objective, predefined navigation, and a dedicated emergency-stop button; the supplied program does not implement these features. Assisted mode gates motion by distance rather than switching to an autonomous detour as described in the report.

This is a bench-scale educational prototype. No occupant capacity or passenger-use validation is supplied, and the firmware has [documented control limitations](docs/SOURCE_NOTES.md#known-code-issues). The organized edition preserves the program's behavior for an accurate project record.

## Original flowchart

![Original report flowchart with manual, autonomous, and safety-mode branches](assets/images/original-flowchart.jpeg)

This flowchart is recovered from PDF page 5. Its Bluetooth connection wait, predefined-route wording, automatic assisted-mode detour, and end-command shutdown describe the report's intended design; they are not all present in `testing.ino`. Joystick mode is implemented in code but absent from this diagram.

## Prototype photographs

![Higher view of the wheelchair model, seat, joystick, and sensor openings](assets/images/prototype-top-view.jpg)

Both supplied photographs are preserved at their original resolution. The PDF itself contains an institution emblem and a flowchart, with no circuit diagram or internal wiring photograph. The [hardware guide](docs/HARDWARE.md) provides a pin table and an explicitly reconstructed system diagram.

## Open and compile

1. Open `firmware/multi_functional_wheelchair/multi_functional_wheelchair.ino` in Arduino IDE. Keep all adjacent `.ino` tabs and `WheelchairConfig.h` together in that folder.
2. Select **Arduino Uno** and verify the sketch. No external Arduino library is required.
3. Review the [hardware notes](docs/HARDWARE.md) and [command guide](firmware/README.md#serial-commands) before uploading or operating the model.

Both the original and organized editions compile for `arduino:avr:uno`. Compilation does not establish physical turning direction, obstacle-detection accuracy, or reliable stopping behavior.

## Repository layout

```text
Multi functional Wheelchair/
├── README.md
├── assets/images/                  # Two PDF figures and two original photos
├── docs/
│   ├── REPORT.md                   # Full report with every supplied image
│   ├── HARDWARE.md                 # Pin map and reconstructed system diagram
│   ├── SOURCE_NOTES.md             # Source inventory and implementation gaps
│   ├── VALIDATION.md               # Checks actually performed
│   ├── asset-manifest.json         # Image/source provenance and SHA-256 hashes
│   └── original-report.pdf
└── firmware/
    ├── README.md
    ├── original_testing/
    │   └── original_testing.ino
    └── multi_functional_wheelchair/
        ├── multi_functional_wheelchair.ino
        ├── WheelchairConfig.h
        ├── Sensors.ino
        ├── Motion.ino
        ├── SerialControl.ino
        └── Modes.ino
```

## Team

Md. Sifat Bin Asad · Mozahidul Haque Shoyeb · Ramisa Rahman · Shayla Mostafiz Samara. Student IDs appear in the [full report](docs/REPORT.md#team).

The supplied material does not specify a license. No license has been assigned to the code, report, photographs, or institution emblem during this conversion.
