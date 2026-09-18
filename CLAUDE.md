# CLAUDE.md

## Project Overview

This project drives a HUB75 RGB LED matrix display using an ESP32.

The immediate goal is to get **ONE LED panel working reliably first**.

Do not attempt to add or configure the second panel until the first panel is fully working and verified.

---

## Hardware

### ESP32
- Board: ESP32-WROOM / generic ESP32 Dev Module
- Development environment: Arduino framework
- Current workflow: Arduino IDE
- Preferred workflow: VS Code + Claude Code + Arduino CLI
- Wi-Fi OTA updates are already working and should be preserved

### HUB75 Interface
- Adafruit Triple LED Matrix Bonnet for Raspberry Pi
- Used as a HUB75 level-shifting/interface board
- Only **Port 1** is used
- The Raspberry Pi header is being driven from the ESP32 using jumper wires
- Do not assume Raspberry Pi GPIO numbering equals ESP32 GPIO numbering

### LED Panel
- Model marking:
  `P5-1921-64X32-8S-H3.3`
- Resolution:
  `64 x 32`
- Scan type:
  `1/8 scan`
- HUB75 interface
- This panel requires special pixel mapping / virtual panel handling
- Standard 64x32 HUB75 assumptions are not sufficient

---

## Current Wiring

Do not alter these GPIO assignments without discussing the change first.

### ESP32 -> HUB75 / Adafruit Bonnet

| Signal | ESP32 GPIO |
|---|---:|
| R1 | 25 |
| G1 | 26 |
| B1 | 27 |
| R2 | 14 |
| G2 | 12 |
| B2 | 13 |
| A | 23 |
| B | 19 |
| C | 5 |
| D | 17 |
| E | not used |
| LAT | 4 |
| OE | 15 |
| CLK | 16 |

The ESP32 and LED power supply share a common ground.

The LED panels are powered from a separate:
- 5V DC
- 10A
- 50W PSU

Do not power the LED panel from the ESP32.

---

## Power Arrangement

- PSU +5V -> LED panel +5V
- PSU GND -> LED panel GND
- PSU +5V -> Adafruit bonnet 5V
- PSU GND -> Adafruit bonnet GND
- PSU GND -> ESP32 GND

The ESP32 may remain USB-powered during development.

---

## Known-Good State

The following have already been proven working:

- ESP32 Wi-Fi
- Arduino OTA
- ESP32 -> Adafruit bonnet signal wiring
- HUB75 data path
- one LED panel powers correctly
- RGB output works
- panel responds correctly to a one-panel pixel mapping test
- the panel needs 1/8-scan remapping
- the library:
  `ESP32-HUB75-MatrixPanel-I2S-DMA`
  is installed
- `Adafruit GFX` is installed

The one-panel `Pixel_Mapping_Test` example from the HUB75 library worked correctly when adapted to:
- 64x32
- 1/8 scan
- custom GPIO mapping above

The library file:
`ESP32-VirtualMatrixPanel-I2S-DMA.h`
contains support for:
`FOUR_SCAN_32PX_HIGH`

However, previous attempts to make two chained 64x32 1/8-scan panels behave as one 128x32 display produced incorrect coordinate mapping.

Do not attempt the second panel yet.

---

## Immediate Goal

Get ONE 64x32 panel working cleanly and reproducibly using code in this repository.

The first milestone should be a simple static diagnostic display such as:

- border around the full 64x32 display
- "HOT TUB"
- a temperature value such as "38.5C"

The entire 64x32 coordinate space must be verified.

Avoid adding unnecessary animation, web interfaces, or additional features until the one-panel baseline is proven.

---

## Development Workflow

Prefer a command-line workflow so Claude Code can:

1. inspect source files
2. compile
3. inspect compiler errors
4. fix code
5. upload to the ESP32
6. verify serial output

### Arduino CLI

Check whether `arduino-cli` is already installed:

```bash
arduino-cli version

If it is not installed, install it using an appropriate Windows method.

Do not install unrelated tools or change system-wide configuration unnecessarily.

After installation:

- verify it runs
- identify the ESP32 board core
- identify the correct USB COM port
- compile the current sketch
- upload over USB

Prefer OTA uploads once the baseline USB compile/upload workflow has been verified. Keep USB available as the recovery/debug path.

---

## Arduino Board

Use the equivalent of:

`ESP32 Dev Module`

Do not guess the fully-qualified board name.

Use Arduino CLI commands to inspect installed cores and determine the correct FQBN.

---

## Serial Diagnostics

Use:

`115200 baud`

Useful startup messages should include:

- display initialization
- Wi-Fi connection
- IP address
- OTA ready
- display test confirmation

Do not remove useful serial diagnostics while debugging.

---

## Secrets

Wi-Fi and OTA credentials are stored in:

`secrets.h`

This file must not be committed to Git.

Make sure `.gitignore` contains:

```gitignore
secrets.h
```

Do not print, log, or expose credential values.

---

## Git Rules

This repository is under Git.

Before significant changes:

- inspect current Git status
- prefer small commits
- do not rewrite history
- do not force-push
- do not commit secrets
- do not delete known-good code without preserving it

If experimentation is needed, prefer a branch or small reversible commits.

---

## Important Debugging Rules

- Do not change wiring and software at the same time
- Do not change GPIO assignments unless necessary
- Do not jump to the two-panel configuration
- Do not assume standard 1/16-scan 64x32 behaviour
- Treat this panel as a special 64x32 1/8-scan device
- Prefer controlled diagnostic patterns over complex animations
- When a test fails, isolate one variable at a time
- Preserve any known-good one-panel configuration

---

## Later Goal

Only after the single panel is proven stable:

- connect Panel 1 OUT -> Panel 2 IN
- power both panels in parallel from the 5V PSU
- extend the logical display from 64x32 to 128x32
- preserve the known-good 1/8-scan behaviour
- diagnose panel-boundary mapping carefully

Do not begin this stage until explicitly asked.
