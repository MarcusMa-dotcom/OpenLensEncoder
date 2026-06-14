# Wiring Guide — ESP32 Lens Encoder

## ESP32 Pin Assignment

### Encoder 1 — Zoom

| Encoder Pin | ESP32 GPIO | Label  |
|-------------|-----------|--------|
| CLK (A)     | GPIO 21   | D21    |
| DT  (B)     | GPIO 22   | D22    |
| SW          | GPIO 23   | D23    |
| VCC         | 3.3 V     | —      |
| GND         | GND       | —      |

### Encoder 2 — Focus

| Encoder Pin | ESP32 GPIO | Label  |
|-------------|-----------|--------|
| CLK (A)     | GPIO 16   | RX2    |
| DT  (B)     | GPIO 17   | TX2    |
| SW          | GPIO 18   | D18    |
| VCC         | GPIO 19   | D19 *  |
| GND         | GND       | —      |

\* GPIO 19 is used to power the encoder VCC so the encoder can be switched off in software.
  If this is not needed, connect VCC directly to the 3.3 V rail and set `ROTARY_ENCODER_FOCUS_VCC_PIN` to `-1`.

## Safe GPIO Reference

For a complete ESP32 GPIO compatibility table see:
https://randomnerdtutorials.com/esp32-pinout-reference-gpios/

## Lens Coupling

The rotary encoders are mechanically coupled to the lens focus/zoom ring via:
- A **mod 0.8 gear and timing belt** (Lanparte compatible)
- 3D-printed mounting bracket (Elegoo Mars 3 resin printer, 32 mm / 40 teeth gear)

Formula for gear tooth count:  
`Z = D / m`  (Z = teeth, D = diameter in mm, m = module)

Example: 32 mm diameter, module 0.8 → Z = 32 / 0.8 = **40 teeth**

## Fujinon Broadcast Lens Direct Connection (advanced)

Fujinon S6/S8/M6/T5D/T9/S10 series lenses provide a **20-pin HIROSE HR25A-9P-20P**
expansion connector with raw encoder outputs for Zoom, Focus and Iris (10–14 bit resolution).
These signals can be connected directly to the ESP32 ADC or quadrature decoder pins,
eliminating the external mechanical encoder.

See Appendix A3 of the original thesis (Fujinon Lens Interface Information v1.03) for the
full pinout.
