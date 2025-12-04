# Wiring

- IR receiver:
  - VCC -> 5V
  - GND -> GND
  - OUT -> Arduino digital pin (recommended D2)

- Outputs (example using MOSFET low-side switching):
  - Headlight Gate -> D3 (PWM capable)
  - Tail/Brake Gate -> D5
  - Left Indicator Gate -> D6
  - Right Indicator Gate -> D7
  - Horn -> D8

- Power:
  - For LEDs: 5V regulated supply -> common anode, MOSFETs switch ground.
  - For 12V lamps: battery +12V to lamp positive, lamp negative to MOSFET drain, MOSFET source to GND. Common ground is mandatory.

Safety:
- Use flyback diodes for inductive loads.
- Add gate resistors (100Ω) and pulldowns (10k) on MOSFET gates.
- Test with LEDs before connecting high-power lamps.
