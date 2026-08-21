#include "button.h"
#include "config.h"

void buttonInit(Button &btn, uint8_t pin) {
  btn.pin = pin;
  pinMode(pin, INPUT_PULLUP);

  // Los botones son activos en bajo (INPUT_PULLUP): en reposo el pin lee
  // HIGH, y al presionar el botón conecta el pin a GND (LOW).
  btn.rawReading = (digitalRead(pin) == LOW);
  btn.state = btn.rawReading;
  btn.lastChangeMs = millis();
  btn.pressedEvent = false;
  btn.releasedEvent = false;
}

void buttonUpdate(Button &btn) {
  btn.pressedEvent = false;
  btn.releasedEvent = false;

  bool reading = (digitalRead(btn.pin) == LOW);

  if (reading != btn.rawReading) {
    btn.rawReading = reading;
    btn.lastChangeMs = millis();
  }

  if ((millis() - btn.lastChangeMs) >= DEBOUNCE_MS && reading != btn.state) {
    btn.state = reading;
    if (btn.state) {
      btn.pressedEvent = true;
    } else {
      btn.releasedEvent = true;
    }
  }
}
