# Firmware Architecture

Modules:
- IR Decoder: reads raw codes, supports NEC and RC5 (using IRremote library).
- Command Mapper: maps raw codes to actions (toggle headlight, left, right, hazard, horn, brake).
- Output Controller: maintains state, handles PWM for headlight dimming, non-blocking blink for indicators.
- Persistence: optional EEPROM storage for last-known states.
- Diagnostics: serial dump mode to learn IR codes from a remote.

Timing:
- Use `millis()` for non-blocking blink timers.
- Keep IR decoding responsive by avoiding long delays.

State diagram:
- Normal -> Headlights On/Off
- Indicators: Idle -> LeftBlinking/RightBlinking -> Hazard overrides
- Brake: momentary or latched depending on remote mapping
