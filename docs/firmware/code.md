# Firmware / Code

Place the Arduino sketch in `/src` (e.g., `diecast_controller.ino`). Below is a compact version of the sketch — move into a proper `.ino` file for development.

```cpp
#include <IRremote.h>
// ... (same sketch as earlier, extracted to .ino)
```

Tips:
- Use `IRrecvDumpV2` example from IRremote library to capture your remote's codes.
- Use `analogWrite()` for PWM dimming on PWM-capable pins.
- Avoid `delay()` for blink logic; use non-blocking `millis()`.
