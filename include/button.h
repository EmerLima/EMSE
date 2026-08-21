#pragma once

#include <Arduino.h>

// Botón con anti-rebote (debounce) no bloqueante, basado en millis().
// Se debe llamar a buttonUpdate() en cada iteración del loop principal;
// nunca bloquea ni usa delay().
struct Button {
  uint8_t pin = 0;
  bool state = false;        // estado ya "debounced": true = presionado
  bool rawReading = false;   // última lectura cruda del pin
  unsigned long lastChangeMs = 0;
  bool pressedEvent = false;  // true durante UN ciclo al pasar a presionado
  bool releasedEvent = false; // true durante UN ciclo al pasar a soltado
};

void buttonInit(Button &btn, uint8_t pin);
void buttonUpdate(Button &btn);
