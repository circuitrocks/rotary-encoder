/*
 * Rotary Encoder (KY-040 / EC11) Demo
 * ------------------------------------
 * Reads an incremental rotary encoder with a push-button and prints
 * the running position counter plus button events.
 *
 * No external library required.
 *
 * Target board: Arduino Uno (or any Arduino)
 * Wiring (KY-040 / EC11 module):
 *   ENC GND  -> Arduino GND
 *   ENC +    -> Arduino 5V (or 3.3V)
 *   ENC SW   -> Arduino D4   (push-button, active LOW)
 *   ENC DT   -> Arduino D3
 *   ENC CLK  -> Arduino D2
 *
 * Uses pin-change polling (no interrupts). For fast rotation, switch
 * to attachInterrupt() on CLK or use the Encoder library.
 *
 * (c) 2026 Circuitrocks. Released under the MIT License.
 * https://github.com/circuitrocks
 */

const uint8_t CLK_PIN = 2;
const uint8_t DT_PIN  = 3;
const uint8_t SW_PIN  = 4;

long counter = 0;

void setup() {
  Serial.begin(9600);
  pinMode(CLK_PIN, INPUT_PULLUP);
  pinMode(DT_PIN,  INPUT_PULLUP);
  pinMode(SW_PIN,  INPUT_PULLUP);
  Serial.println(F("Rotary encoder ready. Turn the knob, press the button."));
}

void loop() {
  static uint8_t lastClk = HIGH;
  static uint8_t lastSw  = HIGH;

  uint8_t clk = digitalRead(CLK_PIN);
  uint8_t dt  = digitalRead(DT_PIN);
  uint8_t sw  = digitalRead(SW_PIN);

  // Rotation: act on CLK falling edge. DT level tells us direction.
  if (lastClk == HIGH && clk == LOW) {
    if (dt == HIGH) {
      counter++;
    } else {
      counter--;
    }
    Serial.print(F("counter = "));
    Serial.println(counter);
  }
  lastClk = clk;

  // Button: act on falling edge (press).
  if (lastSw == HIGH && sw == LOW) {
    Serial.println(F("BUTTON pressed"));
    delay(20);   // crude debounce
  }
  lastSw = sw;
}
