# Validation Record

Prepared on **29 November 2026**.

## Arduino Uno compilation

Both editions compiled successfully for `arduino:avr:uno` with compiler warnings set to `all`:

- Arduino CLI **1.6.0**.
- Arduino AVR Boards **1.8.8**.
- AVR GCC **7.3.0-atmel3.6.1-arduino7**.
- No external library dependency.

| Sketch | Result | Program storage | Global/static RAM |
| --- | --- | ---: | ---: |
| Original `testing.ino` copy | Pass, exit code 0 | 5,994 / 32,256 bytes | 292 / 2,048 bytes |
| Organized multi-tab sketch | Pass, exit code 0 | 5,994 / 32,256 bytes | 292 / 2,048 bytes |

Both editions report the original unused `distFront` local in `backward()` and unused `threshold` local in `joystickControl()`. The Arduino core also reports unused `tag` parameters in `new.cpp`. These findings were retained and documented rather than removed from the historical code. The CLI printed a Windows Documents-folder lookup message; compilation still completed successfully using workspace-local tools and build paths.

Equivalent build commands, from the project folder:

```sh
arduino-cli compile --fqbn arduino:avr:uno --warnings all firmware/original_testing
arduino-cli compile --fqbn arduino:avr:uno --warnings all firmware/multi_functional_wheelchair
```

The actual validation used explicit CLI configuration/build paths under `.work`, outside `Github Push`. Compiler downloads, caches, and generated binaries are excluded from the upload folder. Equal build sizes are not a claim of byte-identical binaries.

## Source and asset checks

The validation script checks that:

- The archived PDF and original sketch match the supplied files byte-for-byte and match their manifest hashes.
- Both supplied photographs are copied byte-for-byte at their original dimensions.
- Both placed PDF images are included, and all four project images decode, match the manifest, and are embedded in the full Markdown report.
- All 20 original function bodies and all original global declarations are retained in the organized source after ignoring formatting and added file-level scaffolding.
- Every local Markdown/image link and section anchor across `Github Push` resolves within that upload folder.
- Markdown fences are balanced, no Unicode replacement characters are present, and each of the two Arduino sketch folders has a matching main `.ino` filename.

All checks passed. The local-link check covered **149** references across both prepared projects in `Github Push`. The wheelchair package contains **19 files**, including all four source images.

The six PDF pages were read through text extraction and inspected as rendered pages. The original flowchart and both supplied full-resolution photographs were also inspected individually.

## Source review

The [firmware command table](../firmware/README.md#serial-commands), [pin map](HARDWARE.md#code-derived-pin-map), joystick decision table, and [known-issue audit](SOURCE_NOTES.md#known-code-issues) are derived from reading the supplied code. They are not runtime or simulator results.

The default `pulseIn()` timeout and return type were checked against the installed AVR core's `Arduino.h` and `wiring_pulse.c`. Other original firmware behavior, including signed duration storage, recursive reverse calls, reversed turn diagnostics, and non-global stop handling, remains unchanged.

## Verification limits

No physical board was connected, no sketch was uploaded, and no simulator, passenger, obstacle-course, stopping-distance, or load test was run. Build success confirms compatibility with the selected Uno toolchain; it does not establish correct wiring, motor direction, Bluetooth behavior, collision prevention, or suitability for carrying a person.

[Back to overview](../README.md)
