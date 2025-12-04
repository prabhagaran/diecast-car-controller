#include <IRremote.h>

// Pin definitions
const uint8_t PIN_IR = 2;      // interrupt-capable
const uint8_t PIN_HEAD = 3;
const uint8_t PIN_TAIL = 5;
const uint8_t PIN_LEFT = 6;
const uint8_t PIN_RIGHT = 7;
const uint8_t PIN_HORN = 8;
const uint8_t PIN_BRAKE = 9;

// Placeholder IR codes. Replace using IRrecvDumpV2.
const unsigned long KEY_HEAD_TOGGLE = 0xFFA25D;
const unsigned long KEY_LEFT = 0xFF629D;
const unsigned long KEY_RIGHT = 0xFFE21D;
const unsigned long KEY_HAZARD = 0xFF22DD;
const unsigned long KEY_HORN = 0xFF02FD;
const unsigned long KEY_BRAKE = 0xFFC23D;

IRrecv irrecv(PIN_IR);
decode_results results;

bool head_on = false;
bool hazard = false;
bool left_indicator = false;
bool right_indicator = false;
bool brake_on = false;
bool horn_on = false;

unsigned long blink_interval = 400;
unsigned long last_blink = 0;
bool blink_state = false;

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn();
  pinMode(PIN_HEAD, OUTPUT);
  pinMode(PIN_TAIL, OUTPUT);
  pinMode(PIN_LEFT, OUTPUT);
  pinMode(PIN_RIGHT, OUTPUT);
  pinMode(PIN_HORN, OUTPUT);
  pinMode(PIN_BRAKE, OUTPUT);
  digitalWrite(PIN_HEAD, LOW);
  digitalWrite(PIN_TAIL, LOW);
  digitalWrite(PIN_LEFT, LOW);
  digitalWrite(PIN_RIGHT, LOW);
  digitalWrite(PIN_HORN, LOW);
  digitalWrite(PIN_BRAKE, LOW);
}

void loop() {
  if (irrecv.decode(&results)) {
    unsigned long code = results.value;
    Serial.print("IR Code: 0x"); Serial.println(code, HEX);
    if (code == KEY_HEAD_TOGGLE) {
      head_on = !head_on;
    } else if (code == KEY_LEFT) {
      if (hazard) { hazard = false; left_indicator = false; right_indicator = false; }
      left_indicator = !left_indicator;
    } else if (code == KEY_RIGHT) {
      if (hazard) { hazard = false; left_indicator = false; right_indicator = false; }
      right_indicator = !right_indicator;
    } else if (code == KEY_HAZARD) {
      hazard = !hazard;
      if (hazard) { left_indicator = true; right_indicator = true; }
      else { left_indicator = false; right_indicator = false; }
    } else if (code == KEY_HORN) {
      horn_on = !horn_on;
      digitalWrite(PIN_HORN, horn_on ? HIGH : LOW);
    } else if (code == KEY_BRAKE) {
      brake_on = !brake_on;
      digitalWrite(PIN_BRAKE, brake_on ? HIGH : LOW);
    }
    irrecv.resume();
  }

  unsigned long now = millis();
  if (now - last_blink >= blink_interval) {
    last_blink = now;
    blink_state = !blink_state;
  }

  if (hazard) {
    digitalWrite(PIN_LEFT, blink_state ? HIGH : LOW);
    digitalWrite(PIN_RIGHT, blink_state ? HIGH : LOW);
  } else {
    digitalWrite(PIN_LEFT, (left_indicator && blink_state) ? HIGH : LOW);
    digitalWrite(PIN_RIGHT, (right_indicator && blink_state) ? HIGH : LOW);
  }

  digitalWrite(PIN_TAIL, head_on ? HIGH : LOW);
  digitalWrite(PIN_HEAD, head_on ? HIGH : LOW);

  delay(10);
}
