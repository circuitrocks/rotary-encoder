# Rotary Encoder — KY-040 / EC11 with push-button

Sample sketch for the **[Rotary Encoder Module (KY-040 compatible)](https://circuit.rocks/products/rotary-encoder-module)**, sold by [Circuitrocks](https://circuit.rocks/).

This example reads an incremental rotary encoder with a built-in push-button and prints rotation events (with direction) and button presses. **No external library required.**

## What you need

- 1x KY-040 / EC11 rotary encoder module (with push-button)
- 1x Arduino Uno (or compatible)
- 5x jumper wires

## Wiring

| Encoder pin | Arduino Uno pin |
|-------------|-----------------|
| GND         | GND             |
| `+`         | 5V (or 3.3V)    |
| SW          | D4              |
| DT          | D3              |
| CLK         | D2              |

The module has internal pull-up resistors, but the sketch also enables Arduino's internal pull-ups for safety. Either way works.

## How to use

1. Open `rotary-encoder.ino` in the Arduino IDE.
2. Select **Tools → Board → Arduino Uno** and the correct COM port.
3. Click **Upload**.
4. Open **Tools → Serial Monitor**, baud rate **9600**.
5. **Turn the knob clockwise** — `counter` increases by 1 per detent.
6. **Turn counter-clockwise** — `counter` decreases.
7. **Press the knob** — "BUTTON pressed" prints.

## How it works

The KY-040 has two quadrature outputs: CLK and DT. As the shaft turns, they produce a two-phase square wave 90° out of phase. The sketch:

1. Watches for a falling edge on CLK (one detent worth of rotation).
2. Reads DT at that moment: if DT is HIGH → clockwise; LOW → counter-clockwise.

This polling approach handles slow-to-moderate rotation. For high-speed encoders or precise applications, switch to hardware interrupts via `attachInterrupt(digitalPinToInterrupt(CLK_PIN), ...)` or use the `Encoder` library by Paul Stoffregen.

## Notes

- KY-040 modules are notoriously bouncy. The sketch's edge detection gives one count per detent on most units. If you see double-counts, increase debounce delay or switch to an interrupt-based reader.
- If direction is reversed (CW makes counter decrease), swap the wires on CLK and DT, or flip the comparison in the sketch.

## More info & pinout

[Rotary encoder product page on circuit.rocks](https://circuit.rocks/products/rotary-encoder-module)

## Troubleshooting

- **Counter skips by 2s or 4s** — common KY-040 bounce. Increase the polling rate or use the `Encoder` library which handles this internally.
- **Direction is reversed** — swap CLK and DT, or change `if (dt == HIGH)` to `if (dt == LOW)`.
- **Button "stuck pressed"** — wire is broken or shorted. The internal pull-up should hold the line HIGH when not pressed.
- **No counts at all** — check CLK and DT wires. They look identical on the module — easy to swap with the `+` and GND wires.

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [circuit.rocks](https://circuit.rocks/) — happy to help our customers get their modules working.
