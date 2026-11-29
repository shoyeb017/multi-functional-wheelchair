# Source Notes and Implementation Audit

## Supplied files

| Original file | Repository copy / use |
| --- | --- |
| `MMA_project_proposal_report.pdf` | [original-report.pdf](original-report.pdf), byte-identical copy |
| `testing.ino` | [original_testing.ino](../firmware/original_testing/original_testing.ino), byte-identical file with a folder-matching filename |
| `IMG20240914205426.jpg` | [prototype-top-view.jpg](../assets/images/prototype-top-view.jpg), byte-identical copy |
| `IMG20240914205430.jpg` | [prototype-front-view.jpg](../assets/images/prototype-front-view.jpg), byte-identical copy |

The PDF prints **21 May 2024** on page 2. Its filename includes “proposal” while the cover says “Project Report.” This edition calls it the original report without treating every described feature as a completed implementation. The photo filenames are not used to infer a test date.

No LaTeX source, circuit schematic, editable flowchart, mobile app, internal wiring photo, or measured test dataset was supplied for this project.

## Page coverage

| Physical PDF page | Content | Markdown treatment |
| --- | --- | --- |
| 1 | Institution, emblem, course, project, group, members | Report identity and team table; emblem extracted |
| 2 | Project date, introduction, objectives | Introduction/objectives with implementation distinctions |
| 3 | Manual/autonomous modes, speed and stop claims, start of mixed-mode discussion | Reported functionalities and feature comparison |
| 4 | Remainder of mixed-mode discussion, component list and budget | Assisted-mode distinction and original 6,350 Tk budget |
| 5 | Flowchart | Original image embedded in overview and full report |
| 6 | Conclusion | Conclusion rewritten with the evidence limits stated |

## Image preservation

The PDF contains two placed images: the MIST emblem and flowchart. Both are included, along with the two separately supplied photographs. All **four images** are embedded in [REPORT.md](REPORT.md).

The flowchart's embedded JPEG is extracted directly. The emblem is rendered against white at approximately its embedded resolution to retain the PDF soft mask. The two project photographs are copied unchanged at 3000 × 4000 pixels. [asset-manifest.json](asset-manifest.json) records original filenames, PDF pages, dimensions, and SHA-256 hashes.

The system diagrams in the Markdown files are editorial Mermaid reconstructions, explicitly labeled. No original circuit diagram was present, and no fabricated circuit or replacement photograph has been added.

## Feature comparison

| Feature | Report | Supplied sketch |
| --- | --- | --- |
| Bluetooth manual movement | Described | Single-character control over hardware `Serial`; HC-05 wiring/pairing is not specified |
| User-adjustable speed | Described | Absent; fixed PWM 160 |
| Battery monitoring | Included in objectives | Absent; no sensing input or calculation |
| Real-time feedback | Speed/direction feedback described | Text diagnostics only; no measured speed or app protocol |
| Predefined route | Described in autonomous mode | Absent; reactive distance branches only |
| Obstacle avoidance | Described | Four-ranging-channel routine with timed turns and recursive reverse handling |
| Mixed mode | Autonomous detour, then return to manual | `safety()` gates a requested direction using a 20 cm reading; no detour call |
| Emergency-stop button | Described and budgeted | No input pin or button handler; `S` is explicit only in manual control |
| End-command shutdown | Shown in flowchart | No explicit shutdown command |
| Bluetooth-connection wait | Shown in flowchart | No connection-status input or wait routine |
| Joystick control | Not discussed in PDF | Fourth mode using A0/A1; joystick visible in photos |
| Sensor quantity | Two budgeted | Four trigger/echo pairs |

## Known code issues

These findings come from source inspection, not a physical test. Both included editions retain them to preserve the supplied implementation.

| Area | Finding and consequence |
| --- | --- |
| Stop behavior | `S` is not handled globally. Autonomous and joystick modes can consume the character and continue their own control logic. Returning to manual does not itself stop the motors. |
| Mode transitions | Serial helpers change `flag`, but the remainder of the current mode iteration may still run and issue motion commands before the loop condition is checked again. |
| Blocking operations | `delay()` and `pulseIn()` block. Repeated 500-call polling loops do not provide a guaranteed response bound or interrupt the blocking calls. |
| Echo duration storage | `pulseIn()` returns `unsigned long`, but its result is stored in signed `int` variables. On the verified Uno target, a sufficiently long pulse can overflow the signed 16-bit storage. |
| Echo timeout and validity | No explicit timeout is supplied; the validation AVR core defaults to 1,000,000 μs. Timeout results become zero distance, with no separate validity status. |
| Recursive reverse | `backward()` can call itself repeatedly when both sides are below 20 cm and the rear is above 20 cm, increasing stack use. It starts reversing before fresh measurements and has its rear guard commented out. |
| Serial consumers | Several helpers read and overwrite the shared `bt` character. In `safety()`, a repeated `check2()` loop can drain available bytes before a subsequent `Serial.read()`; an empty read can then replace the command. Line endings are not filtered. |
| Unreachable comparisons | Mode checks for `W/U/X` are nested inside the `bt == 'L'` branch of `safety()`, making those particular comparisons unreachable. Separate `check2()` calls do provide mode switching. |
| Direction diagnostics | `right()` prints `left`; `left()` prints `right`. Physical wheel mapping remains unverified. |
| Command latching | Manual mode retains the last output when no new valid command arrives; no disconnect timeout is present. Joystick mode applies no obstacle check. |
| Threshold boundaries | Autonomous branches mix `< 25`, `> 25`, and the reverse helper's 20 cm rules; some exact boundary combinations select no new maneuver. |
| Unused code/data | `safety1()` is not called by active dispatch; `ledPin` is unused and shares D13 with the rear trigger; `threshold` and the reverse helper's `distFront` are unused. |

These findings explain the current source; the organized edition is not a corrective firmware release. A future repair should be reviewed and tested separately against the model's actual wiring and intended behavior.

## Organization changes

The original file is archived without byte changes. The organized copy relocates globals to `WheelchairConfig.h`, distributes all 20 original function definitions across `.ino` tabs, normalizes indentation, and adds file-level provenance comments. Function bodies and global declarations are compared with the supplied file during validation. No threshold, mode letter, motor output, diagnostic string, or delay is deliberately altered.

## Attribution and licensing

The cover identifies Group B-6 and the four named students; no individual contribution matrix or external bibliography is supplied. The PDF, code, and photographs contain no explicit project license. The MIST emblem is reproduced as a report artifact; no new ownership or reuse license is asserted.

[Back to overview](../README.md)
