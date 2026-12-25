# Smart Parking Wokwi circuit

Two bay parking assistant for an Arduino Uno. The wiring in `diagram.json` is a reference layout, since the original capstone pin map was not available.

![Real Wokwi run of the two bay parking circuit with the LCD reading FREE 2 / 2](screenshot.png)

## Files

- `sketch.ino`: Arduino Uno sketch with `LiquidCrystal` and `Servo`.
- `diagram.json`: parts and wiring for Wokwi.
- `libraries.txt`: Wokwi library list.
- `screenshot.png`: real Wokwi editor run with both sensors at 60 cm, LCD `FREE 2 / 2`, both green LEDs on, serial `free=2/2 gate=OPEN`.
- `screenshot-occupied.png`: real Wokwi editor run with both sensors at 20 cm, LCD `FREE 0 / 2`, both red LEDs on, servo at 0 degrees, serial `free=0/2 gate=CLOSED`.
- `wokwi.toml`: Wokwi for VS Code and Wokwi CLI configuration.

## Wiring

| Function | Uno pin |
| --- | --- |
| Bay 1 HC-SR04 TRIG, ECHO | D2, D3 |
| Bay 2 HC-SR04 TRIG, ECHO | D4, D5 |
| Bay 1 green LED, red LED | D6, D7 |
| Bay 2 green LED, red LED | D8, D9 |
| Gate servo PWM | D10 |
| LCD1602 RS, E | A0, A1 |
| LCD1602 D4, D5, D6, D7 | A2, A3, A4, A5 |

All HC-SR04 modules and the servo use 5V and GND. Each LED has a 220 ohm resistor in series. The LCD1602 runs in 4 bit mode with VSS, V0, RW and K on GND and VDD and A on 5V.

## What you will see

- Both HC-SR04 start at 60 cm. The LCD reads `FREE 2 / 2` on line 1 and `B1 FREE B2 FREE` on line 2. Both green LEDs are on and the gate servo is at 90 degrees.
- Click bay 1's HC-SR04 and drag its distance slider below 30 cm. The bay 1 red LED turns on, its green LED turns off, the LCD shows `FREE 1 / 2` and `B1 OCC  B2 FREE`, and the gate stays open.
- Make both bays occupied. The LCD shows `FREE 0 / 2`, both red LEDs are on and the gate servo moves to 0 degrees.
- The serial monitor at 115200 baud prints `bay1=..cm bay2=..cm free=n/2 gate=OPEN` or `CLOSED` every 500 ms.

## Run

[![Run in Wokwi](https://img.shields.io/badge/Wokwi-Run%20the%20circuit-0091DD?style=flat-square)](https://wokwi.com/projects/484367128289681409)

**Run the public project:** https://wokwi.com/projects/484367128289681409

Open the link and press Start, then click a sensor and move its slider. The wiring is my reference layout, since the original pin map was not available.

To run the same files in a blank Wokwi project, create a new Arduino Uno project and paste in `sketch.ino`, `diagram.json` and `libraries.txt`, or open this folder in Wokwi for VS Code and start the simulator.

To build the firmware for Wokwi for VS Code with arduino-cli:

```
arduino-cli compile --fqbn arduino:avr:uno --output-dir build .
```

The build output is `build/sketch.ino.hex` and `build/sketch.ino.elf`, which is where `wokwi.toml` points.

## Notes

The circuit is a reference build, not the original 2024 hardware. The 95 percent detection accuracy from 5 to 100 cm and the loop under 50 ms are from the original capstone notes, not from this Wokwi build. The screenshots are from real Wokwi runs of these files, and the public project is live at https://wokwi.com/projects/484367128289681409.
