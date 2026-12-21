# TVA-OS | TemPad OS

My attempt at making a TVA-inspired TemPad from Marvel's *Loki*!

This project uses an M5Stack Cardputer ADV, a few resistors and wires, and a 3.2" external ILI9341 display.

This is my first showcase of the project. There's still more I want to add and improve!

## Video Showcase



## Hardware

- M5Stack Cardputer ADV
- DIANN 3.2" ILI9341 TFT display
- Jumper wires
- Resistors

## Features

- Custom TVA-inspired interface
- Built-in Cardputer menu
- External 320 × 240 display
- Custom TVA logo and graphics
- Miss Minutes pixel art
- Custom icons for Time Door, Settings, and Directory
- ACTION LIST interface
- Animated Time Door sequence
- Custom grid, colors, and TVA-style details

## Controls

| Key        | Function                      |
| ---------- | ----------------------------- |
| Arrow keys | Navigate the external display |
| 1          | Select OPTIONS                |
| 2          | Select RUN PROGRAM            |
| 3          | Select CLEAR CACHE            |
| Esc        | Return to the home screen     |

The Time Door animation can be started by selecting TIME DOOR and pressing `2`.

## Wiring

The external display connects to the Cardputer ADV through its EXT port.

| Display Pin | Cardputer ADV                         |
| ----------- | ------------------------------------- |
| CS          | G5                                    |
| RST         | G3                                    |
| DC          | G6                                    |
| MOSI / SDI  | G14                                   |
| SCK         | G40                                   |
| VCC         | 5VOUT                                 |
| GND         | GND                                   |
| LED         | Backlight connection through resistor |

**Resistor note:** I used four 1kΩ resistors in parallel, giving approximately 250Ω, because I didn't have a 100Ω resistor available. The correct backlight resistor depends on the display's specifications, so check those before wiring.

Touch and SDO are not currently connected.

## Software

- C++
- Arduino IDE
- M5Cardputer
- M5GFX
- LovyanGFX

I used Canvas sprite buffering to help reduce flickering on the external display. I also included a custom `Panel_ILI9341.hpp` file for the external display configuration.

## Installation

### Requirements

- Arduino IDE
- M5Stack Cardputer ADV
- External ILI9341 display
- ESP32 board support for the Cardputer
- M5Cardputer and M5GFX libraries

### Setup

1. Download this repository using **Code → Download ZIP**.
2. Extract the ZIP file.
3. Make sure all project files are in the same sketch folder, including the `.ino`, `.hpp`, and image header files.
4. Open `TVA-OS.ino` in Arduino IDE.
5. Install the required libraries if you haven't already.
6. Connect your Cardputer ADV to your computer.
7. Select the correct Cardputer board and COM port.
8. Upload the sketch.

Make sure your external display is wired correctly before powering on the project.

## Credits

Inspired by the TVA technology and TemPads from Marvel's *Loki*.

Special thanks to **Mr. Darby Faccinto** for sharing reference material that helped inspire this project.

## AI Tools & Learning

I used AI tools like ChatGPT and Muse as learning resources while working on this project.

AI tools helped me learn about coding concepts, understand parts of the hardware and libraries, and work through problems during development. Muse was used to generate the wiring schematic.

I used these tools as a way to learn new things and understand how different parts of the project work.

**Schematic disclaimer:** The schematic was AI-generated and is intended as a visual reference. Always verify wiring, voltage, and resistor requirements against your actual hardware.

## Project Status

This is still a work in progress! More features, improvements, and updates are planned.

Thanks for checking it out!

---

## Part 2 — v0.2.0

Part 2 brings more features, graphics, and pages to my TVA-inspired TemPad OS!

### What's New
- Added a Timeline page
- Added a Variant Selection menu
- Added a Miss Minutes page
- Added text typing and deleting on the Miss Minutes page
- Added lots of new graphics and UI improvements
- Added placeholder responses for Miss Minutes

The individual Variant pages are still in development.

### Video Showcase

[![TemPad Part 2](https://img.youtube.com/vi/yNupO5nA2SY/0.jpg)](https://youtu.be/yNupO5nA2SY)

[Watch Part 2 on YouTube](https://youtu.be/yNupO5nA2SY)

### AI Disclosure
No AI tools were used for the Part 2 code or graphics. ChatGPT was used to help write the README and project documentation.

### Release
[View TVA-OS v0.2.0](https://github.com/GitDog1203/TVA-OS/releases/tag/v0.2.0)
