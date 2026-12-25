# Smart Parking Assistant

A two bay parking assistant rebuilt as an Arduino Uno Wokwi circuit. One HC-SR04 sensor watches each bay, a green and red LED show whether the bay is free or occupied, a 16x2 LCD and the serial monitor show the free space count, and a servo acts as the gate. The gate stays open while at least one bay is free and closes when both bays are full.

![Real Wokwi run of the two bay parking circuit with the LCD reading FREE 2 / 2 and B1 FREE B2 FREE](wokwi/smart-parking/screenshot.png)

**The wiring is my reference layout, since the original pin map was not available.** The original 2024 capstone used an Arduino and an ultrasonic sensor; the repo did not keep a pin map or parts list, so this build chooses sensible pins and parts for a two bay version.

## Live demo: run it in Wokwi

[![Run in Wokwi](https://img.shields.io/badge/Wokwi-Run%20the%20circuit-0091DD?style=flat-square)](https://wokwi.com/projects/484367128289681409)

**Run it in Wokwi:** https://wokwi.com/projects/484367128289681409

This is a real Wokwi circuit you can press play on. It runs the Arduino Uno sketch on a two bay parking assistant with two HC-SR04 sensors, four LEDs, a gate servo, an LCD1602 and a serial readout. **The wiring is my reference layout, since the original pin map was not available.**

[![Two bay parking circuit running in Wokwi](wokwi/smart-parking/screenshot.png)](https://wokwi.com/projects/484367128289681409)

- At 60 cm on both sensors the LCD reads `FREE 2 / 2` and `B1 FREE B2 FREE`, both green LEDs are on and serial prints `bay1=60cm bay2=60cm free=2/2 gate=OPEN`.
- With both sensors at 20 cm the LCD reads `FREE 0 / 2`, both red LEDs are on, the gate servo moves to 0 degrees and serial prints `free=0/2 gate=CLOSED`.
- The files are in [`wokwi/smart-parking/`](wokwi/smart-parking/README.md) if you want to copy them into your own Wokwi project or open the folder with Wokwi for VS Code.

## What is in the repo

- [`wokwi/smart-parking/sketch.ino`](wokwi/smart-parking/sketch.ino): Arduino Uno firmware. Reads both HC-SR04 sensors, sets the bay LEDs, writes the gate servo, updates the LCD and prints a serial line every 500 ms.
- [`wokwi/smart-parking/diagram.json`](wokwi/smart-parking/diagram.json): Wokwi circuit layout and wiring: Uno, two HC-SR04, four LEDs with 220 ohm resistors, a servo and an LCD1602.
- [`wokwi/smart-parking/libraries.txt`](wokwi/smart-parking/libraries.txt): Wokwi library list (`LiquidCrystal` and `Servo`).
- [`wokwi/smart-parking/screenshot.png`](wokwi/smart-parking/screenshot.png): screenshot of a real run of these files in the Wokwi editor, with the LCD reading `FREE 2 / 2`.
- [`wokwi/smart-parking/screenshot-occupied.png`](wokwi/smart-parking/screenshot-occupied.png): screenshot with both sensors at 20 cm, the LCD reading `FREE 0 / 2`, both red LEDs on and the gate servo at 0 degrees.
- [`wokwi/smart-parking/README.md`](wokwi/smart-parking/README.md): wiring table, behavior and run notes.

## Reference wiring

| Part | Pin | Uno pin |
| --- | --- | --- |
| Bay 1 HC-SR04 | TRIG, ECHO | D2, D3 |
| Bay 2 HC-SR04 | TRIG, ECHO | D4, D5 |
| Bay 1 LEDs | green, red | D6, D7 |
| Bay 2 LEDs | green, red | D8, D9 |
| Gate servo | PWM | D10 |
| LCD1602 (4 bit) | RS, E | A0, A1 |
| LCD1602 (4 bit) | D4, D5, D6, D7 | A2, A3, A4, A5 |
| LCD1602 | VSS, V0, RW, K | GND |
| LCD1602 | VDD, A | 5V |
| Both HC-SR04 and servo | VCC / V+, GND | 5V, GND |

## Behavior

- A bay is occupied when its sensor reads 30 cm or less. That bay shows red and its green LED goes off.
- Free spaces are `2` minus the number of occupied bays.
- The LCD first line reads `FREE n / 2`. The second line reads `B1 FREE B2 FREE`, `B1 OCC  B2 FREE`, and so on.
- The gate servo writes 90 degrees while free spaces are above zero and 0 degrees when both bays are full.
- Every 500 ms the serial monitor at 115200 baud prints a line like `bay1=60cm bay2=60cm free=2/2 gate=OPEN`.
- In Wokwi, click a bay HC-SR04 and move its distance slider. At the default 60 cm on both bays the LCD reads `FREE 2 / 2` and both green LEDs are on. Drop one bay below 30 cm and the red LED comes on, the free count drops, and the servo stays open. Drop both and the gate closes.

## Run it in Wokwi

**Run the public project:** https://wokwi.com/projects/484367128289681409

Open the link, press Start, then click a bay HC-SR04 and move its distance slider. **The wiring is my reference layout, since the original pin map was not available.**

The public Wokwi project is saved and ready to run. The screenshots show the free run at 60 cm and the full run at 20 cm.

To run the same files in a blank Wokwi project:

1. Open Wokwi and create a new Arduino Uno project.
2. Copy `sketch.ino`, `diagram.json` and `libraries.txt` from `wokwi/smart-parking/` into the project, or open the folder with Wokwi for VS Code.
3. Press Start, then click a bay HC-SR04 and move its distance slider.

## Honest notes

- This is a Wokwi rebuild of the capstone idea, not the original 2024 hardware. No physical build was photographed, and the reported 95 percent accuracy from 5 to 100 cm and the feedback loop under 50 ms come from the original project notes, not from this circuit.
- The circuit uses two bays and a gate servo to make the free space behavior visible. The original project used proximity feedback that sped up as the car closed in; that model is still on the portfolio story page.
- Both screenshots are real Wokwi runs of the committed files: default sensors at 60 cm give `free=2/2 gate=OPEN`, and both sensors at 20 cm give `free=0/2 gate=CLOSED`. The public project is live at https://wokwi.com/projects/484367128289681409.
