#include "melody_player.h"

// Fracción del tiempo de cada nota que se deja en silencio antes de pasar
// a la siguiente, para separarlas audiblemente (estilo staccato).
static const float GAP_FRACTION = 0.3f;

void MelodyPlayer::begin() {
  state_ = State::IDLE;
}

void MelodyPlayer::play(const MelodyNote *melody, size_t length, uint32_t tempoMs) {
  melody_ = melody;
  length_ = length;
  tempoMs_ = tempoMs;
  index_ = 0;

  if (length_ > 0) {
    startNote(0);
  }
}

void MelodyPlayer::stop() {
  buzzerNoteOff();
  state_ = State::IDLE;
  melody_ = nullptr;
}

void MelodyPlayer::startNote(size_t index) {
  uint32_t fullDurationMs = tempoMs_ / melody_[index].durationDivisor;
  uint32_t gapMs = (uint32_t)(fullDurationMs * GAP_FRACTION);

  buzzerNoteOn(melody_[index].frequency);
  stepStartMs_ = millis();
  stepDurationMs_ = fullDurationMs - gapMs;
  state_ = State::NOTE;
}

void MelodyPlayer::update() {
  if (state_ == State::IDLE || melody_ == nullptr) {
    return;
  }

  unsigned long elapsed = millis() - stepStartMs_;
  if (elapsed < stepDurationMs_) {
    return;
  }

  if (state_ == State::NOTE) {
    buzzerNoteOff();
    uint32_t fullDurationMs = tempoMs_ / melody_[index_].durationDivisor;
    stepDurationMs_ = (uint32_t)(fullDurationMs * GAP_FRACTION);
    stepStartMs_ = millis();
    state_ = State::GAP;
    return;
  }

  // state_ == State::GAP: pasar a la siguiente nota, o terminar.
  index_++;
  if (index_ >= length_) {
    stop();
    return;
  }
  startNote(index_);
}
