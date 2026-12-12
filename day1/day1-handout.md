# Day 1: Circuits and Simulation (no hardware today)

**Goal today:** learn circuit basics and what an embedded system is, write your first embedded program, and move it onto a virtual ESP32-S3. Everything today runs in the browser, so you can break things freely.
**Read alongside:** [Chapter 1 lecture notes](chapter1-lecture-notes.md) ([PDF](chapter1-lecture-notes.pdf)).
Work in pairs. One person types, the other wires and checks. Swap after each lab.

> **Good habits (start them now, in the simulator)**
> - ESP32-S3 pins are **3.3 V**. Never connect 5 V to a GPIO pin.
> - Always put a 220 Ω resistor in series with an LED.
> - Build the circuit first, then check every wire against the table before you press Start.

---

## Lab 0: Circuits and Embedded Systems in Simulation (130 min)

### What is an embedded system?
An embedded system is a small computer built **into** a device to do one job, often with tight limits on
memory, power and cost, and usually with no screen or keyboard. Your washing machine, a car's ABS and a
smart thermostat all have one. Most follow the same cycle, forever:

![Sense, think, act loop](../diagrams/sense_think_act.png)

| | Your laptop (general purpose) | ESP32-S3 (embedded) |
|---|---|---|
| CPU | multi-GHz, many cores | 240 MHz, 2 cores |
| RAM | 8–32 GB | 512 KB (+ 8 MB PSRAM on some boards) |
| OS | Windows / macOS / Linux | none, or a tiny RTOS (FreeRTOS) |
| Talks to | files, network, screen | **pins**: voltages on wires |

### Why simulators, and why two?
Simulators let you wire circuits and run code with no risk of burning a part and no waiting for kits.
We use two, because each is best at something different:

| | **Tinkercad Circuits** (Labs 0A, 0B) | **Wokwi** (Lab 0C) |
|---|---|---|
| Best for | understanding the **circuit**: voltage, current, resistors | programming the **exact ESP32-S3** you'll use from Day 2 |
| Measures | multimeter, oscilloscope, warns when a part is overloaded | logic analyser; electrically idealised (an LED without a resistor still "works") |
| Boards | Arduino Uno class only | ESP32-S3 (same code as the real board) |

---

### Lab 0A: Circuit basics in Tinkercad (40 min)

Go to **tinkercad.com**, join your class with the code from your instructor, then **Create → Circuit**.
Add a **power supply** (or a breadboard power source) and set it to **3.3 V**: this is the voltage of an ESP32-S3 pin.

**A1. LED and resistor (Ohm's law).** Wire *3.3 V → resistor → LED (anode/long leg) → LED cathode → GND*.

![LED with current-limiting resistor and meters](../diagrams/led_resistor.png)

A red LED drops about **2.0 V** and is happy at about **5–10 mA**.
- Calculate: R = (3.3 V − 2.0 V) / 0.006 A ≈ ___ Ω. We use the next common value, **220 Ω**.
- Add a **multimeter** set to **current (A)**, in series with the LED. Start the simulation. Current = _____ mA.
- Switch the meter to **voltage (V)** and measure across the LED, then across the resistor. Do they add up to 3.3 V?
- Now replace the resistor with a plain wire. What happens, and why? (This is why every LED in this workshop has a resistor.)
- *(Optional)* Try 100 Ω, 470 Ω and 1 kΩ. Record the current and how bright the LED looks. Which values are safe?

**A2. Voltage divider (how sensors become numbers).**

![Voltage divider with potentiometer and LDR](../diagrams/voltage_divider.png)

Wire a **potentiometer**: one end to 3.3 V, the other to GND.
Measure the voltage between the middle pin (wiper) and GND while you turn it.
Then replace it with a **photoresistor + 10 kΩ resistor** in series and measure the midpoint while you change the light slider.
- What range of voltages do you see? In Lab 3 the ESP32's ADC turns exactly this voltage into a number from 0 to 4095.

**A3. Button with a pull-up.** Wire *3.3 V → 10 kΩ resistor → point X → pushbutton → GND*. Measure the voltage at X.

![Button with pull-up resistor](../diagrams/pullup_button.png)

- Button released: ____ V. Button pressed: ____ V.
- Why is the voltage **low** when pressed? In Lab 2 we use the ESP32's *internal* pull-up (`INPUT_PULLUP`) instead of this external resistor.
- What would X read with **no** resistor and the button released? (This "floating" input is a classic bug.)

✅ **Check-off A:** show your measured LED current, and explain why the button reads LOW when pressed.

---

### Lab 0B: Your first embedded program in Tinkercad (40 min)

#### B1. Build the circuit
Start a new circuit and add an **Arduino Uno R3** and a breadboard.

| Part | Connect |
|---|---|
| LED + 220 Ω resistor | pin **5** → resistor → LED anode (long leg); cathode → **GND** |
| Pushbutton | one side → pin **4**, the other side → **GND** (no resistor: we use the internal pull-up) |
| Potentiometer | outer pins → **5V** and **GND**, middle (wiper) → **A0** |

![Lab 0B wiring on Arduino Uno](../diagrams/wiring_lab0b_uno.png)

#### B2. Run the code
Click **Code**, switch from Blocks to **Text**, delete the example and paste in
`code/lab0_tinkercad_uno/lab0_tinkercad_uno.ino`. Click **Start Simulation** and open the **Serial Monitor** at the bottom of the code panel.
- Click and hold the button: the LED should light.
- Click the potentiometer and turn it: watch `pot` change from 0 to 1023.

#### B3. Make it think (challenges)
1. **Break it on purpose.** Swap the LED's legs, or move the button wire to pin 6. What happens? What would you check first on a real board?
2. **Add a rule.** Turn the LED on when the button is pressed **or** the pot is past halfway (Step 2 in the code).
3. *(Optional)* **Add behaviour.** When the pot is past halfway, make the LED blink, with the pot setting the speed.
4. *(Optional)* Put the multimeter across the pot's wiper and GND. Compare the voltage with the `pot` number. What's the formula?

#### Discuss with your partner
- Which lines in the sketch are SENSE, which are THINK and which are ACT?
- `loop()` never ends. How is that different from a program you'd write for a class assignment?
- What can a simulator **not** tell you about the real device? (Think: loose wires, power, noise, heat, timing.)

✅ **Check-off B:** challenge 2 works, and you can point out SENSE, THINK and ACT in your code.
Copy your code: you'll port it to the ESP32-S3 in Lab 0C.

---

### Lab 0C: Port your program to a virtual ESP32-S3 in Wokwi (50 min)

Tinkercad only has the Arduino Uno. From Day 2 you'll use an **ESP32-S3**: a different chip, faster, with Wi-Fi.
**Wokwi** simulates that exact board, so the code you finish today runs unchanged on real hardware tomorrow.

#### C1. Create the project
Go to **wokwi.com**, sign in (free), and start a new **ESP32-S3** project with the **Arduino** template.
Your instructor may give you a link to a ready-made starter instead. You'll see `sketch.ino` (code), `diagram.json` (circuit) and the simulated board.

#### C2. Rebuild the circuit on the ESP32-S3
Use the **+** button to add parts, then drag between pins to wire them. These are the pins you'll use on the real board too:

| Part | Connect |
|---|---|
| LED + resistor (set to **220 Ω**) | **GPIO 5** → resistor → LED anode (**A**); cathode (**C**) → **GND** |
| Pushbutton | one side → **GPIO 4**, the other side → **GND** |
| Potentiometer | **VCC** → **3V3** (not 5V!), **GND** → **GND**, **SIG** → **GPIO 1** |

![ESP32-S3 base circuit](../diagrams/wiring_base_esp32.png)

Find each pin on the board with the pin map:

![ESP32-S3-DevKitC-1 workshop pin map](../diagrams/pinout_esp32s3.png)

#### C3. Port the code
Paste in your Lab 0B sketch. Every line marked `[PORT]` has to change:

| | Arduino Uno (Tinkercad) | ESP32-S3 (Wokwi and real board) |
|---|---|---|
| Logic voltage | 5 V | **3.3 V** |
| Pot pin | `A0` | `1` (GPIO 1) |
| ADC range | 0–1023 (10-bit) | 0–4095 (12-bit) |
| Serial speed | 9600 | 115200 |
| LED and button pins | 5 and 4 | 5 and 4 (same) |

Press **▶ Start**. Hold the button and turn the pot: it should behave exactly as it did in Tinkercad.
If it doesn't, check the wiring and the `[PORT]` lines first.

#### C4. Add a light sensor
Add a **Photoresistor (LDR) Sensor** module: **VCC** → 3V3, **GND** → GND, **AO** → **GPIO 2**.
Read it with `analogRead(2)` and print it. Click the sensor during the simulation and move the lux slider.
- Which way does the number go when it gets darker?

#### C5. Challenges
1. **Night light:** turn the LED on automatically when it's dark (pick a threshold from what you saw in C4).
2. **Compare the simulators:** remove the LED's resistor in Wokwi. What happens? What did Tinkercad do in Lab 0A? Which one is closer to real life?
3. *(Optional)* Add a second LED on GPIO 15 that lights only when the pot is near maximum.

#### Discuss with your partner
- What did you have to change when moving to a different chip, and what stayed the same? Why is that useful?
- Name one thing neither simulator can show you that tomorrow's real board might.

✅ **Check-off C:** your ported sketch runs in Wokwi with the night light working.
**Save your Wokwi project** (or download `sketch.ino`): you'll flash it onto a real board at the start of Day 2.

---

## Wrap-up (20 min)
- Quiz 1 (on paper or online).
- Make sure your Wokwi project is saved. Tomorrow you build the same circuit on a real breadboard.
- **Reflect:** which simulator helped you understand the circuit more, and which helped you more with the code?
