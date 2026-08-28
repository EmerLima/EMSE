#include "buzzer.h"
#include "config.h"

// Canal PWM (LEDC) usado por el buzzer. La API de este core de
// Arduino-ESP32 direcciona el LEDC por canal, no por pin directamente.
static const uint8_t PWM_CHANNEL = 0;

// Resolución del canal PWM (LEDC), en bits. Con 10 bits alcanza de sobra
// para un duty cycle ~50% estable en las frecuencias audibles que vamos a
// generar (notas musicales, ~130-1000 Hz aprox.).
static const uint8_t PWM_RESOLUTION_BITS = 10;

// Frecuencia usada sólo para inicializar el canal LEDC al arrancar;
// se sobreescribe en cada llamada a buzzerNoteOn().
static const uint32_t PWM_INIT_FREQ_HZ = 1000;

void buzzerBegin() {
  ledcSetup(PWM_CHANNEL, PWM_INIT_FREQ_HZ, PWM_RESOLUTION_BITS);
  ledcAttachPin(PIN_BUZZER, PWM_CHANNEL);
  buzzerNoteOff();
}

void buzzerNoteOn(uint16_t frequency) {
  if (frequency == 0) {
    buzzerNoteOff();
    return;
  }
  ledcWriteTone(PWM_CHANNEL, frequency);
}

void buzzerNoteOff() {
  ledcWrite(PWM_CHANNEL, 0);
}
