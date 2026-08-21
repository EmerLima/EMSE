#include "buzzer.h"
#include "config.h"

// Resolución del canal PWM (LEDC), en bits. Con 10 bits alcanza de sobra
// para un duty cycle ~50% estable en las frecuencias audibles que vamos a
// generar (notas musicales, ~130-1000 Hz aprox.).
static const uint8_t PWM_RESOLUTION_BITS = 10;

// Frecuencia usada sólo para inicializar el canal LEDC al arrancar;
// se sobreescribe en cada llamada a buzzerNoteOn().
static const uint32_t PWM_INIT_FREQ_HZ = 1000;

void buzzerBegin() {
  ledcAttach(PIN_BUZZER, PWM_INIT_FREQ_HZ, PWM_RESOLUTION_BITS);
  buzzerNoteOff();
}

void buzzerNoteOn(uint16_t frequency) {
  if (frequency == 0) {
    buzzerNoteOff();
    return;
  }
  ledcWriteTone(PIN_BUZZER, frequency);
}

void buzzerNoteOff() {
  ledcWrite(PIN_BUZZER, 0);
}
