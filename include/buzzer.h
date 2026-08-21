#pragma once

#include <Arduino.h>

// Driver de bajo nivel del buzzer pasivo. No bloquea nunca: sólo
// enciende/apaga el PWM (LEDC) a una frecuencia dada. El control del
// tiempo (cuánto dura cada nota) es responsabilidad de la capa de
// aplicación (ver melody_player.h), no de este driver.

void buzzerBegin();
void buzzerNoteOn(uint16_t frequency);
void buzzerNoteOff();
