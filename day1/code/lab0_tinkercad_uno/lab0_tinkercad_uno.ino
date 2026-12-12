// Lab 0B: Your first embedded program (Tinkercad, Arduino Uno)
// Circuit:
//   LED + 220R : pin 5 -> GND
//   Button     : pin 4 -> GND (internal pull-up)
//   Pot        : ends to 5V and GND, wiper -> A0
//
// Sense - Think - Act:
//   SENSE: read the button and the potentiometer
//   THINK: decide what the LED should do
//   ACT:   drive the LED, report over Serial
//
// In Lab 0C you will port this to the ESP32-S3 in Wokwi. Everything marked [PORT] will need to change.

const int LED_PIN = 5;
const int BUTTON_PIN = 4;
const int POT_PIN = A0;        // [PORT] ESP32-S3 uses GPIO 1
const int POT_MAX = 1023;      // [PORT] Uno ADC is 10-bit; ESP32-S3 is 12-bit (4095)

void setup() {
  Serial.begin(9600);          // [PORT] we use 115200 on the ESP32-S3
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.println("Lab 0: sense - think - act");
}

void loop() {
  // SENSE
  bool pressed = digitalRead(BUTTON_PIN) == LOW;   // pull-up: pressed reads LOW
  int pot = analogRead(POT_PIN);

  // THINK
  // Step 1: LED simply follows the button.
  bool ledOn = pressed;
  // Step 2 (TODO): also turn the LED on when the pot is past halfway (pot > POT_MAX / 2).
  // Step 3 (TODO, optional): when the pot is past halfway, BLINK instead, with the pot setting the speed.

  // ACT
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  Serial.print("button:");
  Serial.print(pressed);
  Serial.print(" pot:");
  Serial.print(pot);
  Serial.print(" led:");
  Serial.println(ledOn);

  delay(100);
}
