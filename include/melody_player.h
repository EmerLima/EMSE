#pragma once

#include <Arduino.h>
#include "buzzer.h"

// Una nota de una melodía: frecuencia (Hz, 0 = silencio) y su duración
// expresada como divisor de una figura redonda (1=redonda, 2=blanca,
// 4=negra, 8=corchea...), igual que en los ejemplos clásicos de Arduino.
struct MelodyNote {
  uint16_t frequency;
  uint8_t durationDivisor;
};

// Reproductor de melodías no bloqueante: avanza nota a nota según millis(),
// se debe llamar a update() en cada iteración del loop principal.
class MelodyPlayer {
 public:
  void begin();
  void play(const MelodyNote *melody, size_t length, uint32_t tempoMs);
  void stop();
  void update();
  bool isPlaying() const { return state_ != State::IDLE; }

 private:
  enum class State { IDLE, NOTE, GAP };

  void startNote(size_t index);

  const MelodyNote *melody_ = nullptr;
  size_t length_ = 0;
  size_t index_ = 0;
  uint32_t tempoMs_ = 500;
  unsigned long stepStartMs_ = 0;
  uint32_t stepDurationMs_ = 0;
  State state_ = State::IDLE;
};
