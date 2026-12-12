# IoT with ESP32-S3 and Arduino: 4-Day Workshop

**Audience:** 2nd-year Software Engineering students (about 10), basic C/C++, new to embedded systems
**Format:** 4 days × 3 hours, hands-on, students work in **5 pairs** (one kit per pair)
**Platform:** ESP32-S3-DevKitC-1, Arduino IDE 2.x, Espressif `esp32` board package **3.x**

## Learning outcomes

By the end of the workshop, students can:

1. Apply basic circuit ideas (Ohm's law, current-limiting resistors, voltage dividers, pull-ups) and measure them in a simulator (Tinkercad).
2. Explain what an embedded system is, prototype a microcontroller circuit and code in simulators (Tinkercad, Wokwi), and port code between boards.
3. Set up the Arduino toolchain for the ESP32-S3 and flash, run and debug a sketch over Serial.
4. Use GPIO for digital input and output, including pull-ups, debouncing and interrupts.
5. Read analog sensors with the ADC and control output brightness with PWM.
6. Write non-blocking code with `millis()` so that several tasks run "at the same time".
7. Connect the board to Wi-Fi and expose sensor data through a small HTTP web server.
8. Publish and subscribe to MQTT topics, and explain why IoT devices use publish/subscribe.
9. Build, demo and explain a small end-to-end IoT system as a team.

## Capstone: Smart Room Monitor

Each pair builds a device that reads temperature, humidity and light, shows them on a live web dashboard
served by the ESP32-S3, publishes them over MQTT, raises an alert (LED or buzzer) when a threshold is
crossed, and accepts commands remotely. Every lab on Days 1 to 3 builds one piece of it.

## Kit per pair

| Item | Qty | Used in |
|---|---|---|
| ESP32-S3-DevKitC-1 + USB-C **data** cable | 1 | All |
| Breadboard + jumper wires (M-M) | 1 set | All |
| LED (any colour) + 220 Ω resistor | 2 | Labs 2, 4 |
| Push button | 1 | Lab 2 |
| 10 kΩ potentiometer | 1 | Labs 3, 4 |
| LDR (photoresistor) + 10 kΩ resistor | 1 | Labs 3, 4, capstone |
| DHT11 or DHT22 temperature/humidity sensor | 1 | Lab 5, capstone |
| Active buzzer (optional) | 1 | Capstone |
| SSD1306 0.96" I2C OLED (optional, stretch goal) | 1 | Capstone |

Each student also needs a laptop with a web browser for the Tinkercad Circuits and Wokwi simulators (both free, no install). Day 1 uses no hardware at all.

Shared: one 2.4 GHz Wi-Fi router or phone hotspot (WPA2-Personal) for the room, and a projector.

## Standard pin map (use it everywhere so code is portable)

| Signal | GPIO | Notes |
|---|---|---|
| External LED | 5 | via 220 Ω to GND |
| Button | 4 | other leg to GND, `INPUT_PULLUP` |
| Potentiometer wiper | 1 | ADC1 |
| LDR divider midpoint | 2 | ADC1 |
| DHT data | 6 | DHT11/22 |
| Buzzer | 7 | optional |
| I2C SDA / SCL | 8 / 9 | optional OLED |
| Onboard RGB LED | 48 (`RGB_BUILTIN`) | 38 on some v1.1 boards |

![ESP32-S3-DevKitC-1 workshop pin map](diagrams/pinout_esp32s3.png)

Avoid GPIO 0, 3, 45, 46 (strapping), 19–20 (USB) and 26–37 (flash/PSRAM).

## Schedule

### Day 1: Circuits and simulation (no hardware)
| Time | Activity |
|---|---|
| 0:00–0:20 | Intro talk: what is an embedded/IoT system, sense–think–act, tour of the ESP32-S3 board |
| 0:20–1:00 | **Lab 0A** Tinkercad circuit basics: Ohm's law and LED resistor, voltage divider, pull-up button |
| 1:00–1:40 | **Lab 0B** Tinkercad: first Arduino sketch (sense–think–act) |
| 1:40–1:50 | Break |
| 1:50–2:40 | **Lab 0C** Wokwi: rebuild the circuit on a virtual ESP32-S3, port the sketch, add a light sensor |
| 2:40–3:00 | Quiz 1, check-offs, reflection |

### Day 2: From simulator to real hardware
| Time | Activity |
|---|---|
| 0:00–0:10 | Recap of Day 1, hand out kits |
| 0:10–0:45 | **Lab 1** Install tools, blink the onboard RGB LED, flash the Lab 0C Wokwi sketch onto the real board |
| 0:45–1:25 | **Lab 2** GPIO: LED + button, debouncing, interrupts |
| 1:25–1:35 | Break |
| 1:35–2:10 | **Lab 3** ADC: potentiometer and LDR, Serial Plotter |
| 2:10–2:45 | **Lab 4** PWM: dimmer and automatic night light |
| 2:45–3:00 | Quiz 2 + check-offs. Homework: reaction-time game in Wokwi |

### Day 3: Connecting to the network
| Time | Activity |
|---|---|
| 0:00–0:10 | Recap of Day 2, check the reaction-time game homework |
| 0:10–0:50 | **Lab 5** Non-blocking code with `millis()` + DHT sensor |
| 0:50–1:40 | **Lab 6** Wi-Fi + on-board web server dashboard |
| 1:40–1:50 | Break |
| 1:50–2:40 | **Lab 7** MQTT publish/subscribe |
| 2:40–2:50 | Capstone briefing (design template is homework) |
| 2:50–3:00 | Quiz 3 + check-offs |

### Day 4: Build and demo
| Time | Activity |
|---|---|
| 0:00–0:15 | Design review: instructor approves each pair's plan |
| 0:15–2:00 | Capstone build (instructor floats, check-in at 1:00) |
| 2:00–2:10 | Break, final tidy-up |
| 2:10–2:50 | Demos: about 8 minutes per pair (5 min demo, 3 min questions) |
| 2:50–3:00 | Quiz 4, retrospective and feedback form |

