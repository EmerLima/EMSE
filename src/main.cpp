#include <Arduino.h>

#include "ble.h"
#include "button.h"
#include "buzzer.h"
#include "config.h"
#include "display.h"
#include "melodies.h"
#include "melody_player.h"
#include "notes.h"

// ---------------------------------------------------------------------------
// Arquitectura: superloop cooperativo no bloqueante.
//
// setup() inicializa cada driver (buzzer, display, botones). loop() hace un
// único paso por todos los módulos en cada vuelta: nadie usa delay(), cada
// módulo guarda su propio estado y decide en base a millis() cuándo actuar.
// Esto mantiene el sistema siempre responsivo (los botones se leen ~cada
// vuelta de loop, típicamente cientos de veces por segundo).
// ---------------------------------------------------------------------------

struct NoteButton {
  Button button;
  uint16_t frequency;
  const char *name;
};

static const uint8_t buttonPins[NUM_BUTTONS] = {
    PIN_BUTTON_1, PIN_BUTTON_2, PIN_BUTTON_3, PIN_BUTTON_4};

static NoteButton noteButtons[NUM_BUTTONS] = {
    {Button{}, NOTE_C4, "DO"},
    {Button{}, NOTE_D4, "RE"},
    {Button{}, NOTE_E4, "MI"},
    {Button{}, NOTE_F4, "FA"},
};

static MelodyPlayer melodyPlayer;
static int8_t activeNoteIndex = -1;  // -1 = ninguna tecla sostenida
static bool wasMelodyPlaying = false;

// Un botón físico y un botón virtual (BLE) disparan exactamente lo mismo:
// no importa el origen, sólo el índice de nota (0=DO..3=FA).
static void handleNotePress(uint8_t index) {
  buzzerNoteOn(noteButtons[index].frequency);
  displayShowNote(noteButtons[index].name);
  activeNoteIndex = index;
}

static void handleNoteRelease(uint8_t index) {
  if (activeNoteIndex != index) {
    return;
  }
  buzzerNoteOff();
  displayShowIdle();
  activeNoteIndex = -1;
}

void setup() {
  Serial.begin(115200);

  buzzerBegin();
  displayInit();
  melodyPlayer.begin();
  bleBegin("Piano-ESP32");

  for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
    buttonInit(noteButtons[i].button, buttonPins[i]);
  }

  displayShowBoot();
  melodyPlayer.play(demoMelody, demoMelodyLength, DEMO_MELODY_TEMPO_MS);
  wasMelodyPlaying = true;
}

void loop() {
  melodyPlayer.update();
  bool melodyPlaying = melodyPlayer.isPlaying();

  // Transición: la melodía de bienvenida terminó -> mostrar modo teclado.
  if (wasMelodyPlaying && !melodyPlaying) {
    displayShowIdle();
  }
  wasMelodyPlaying = melodyPlaying;

  for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
    buttonUpdate(noteButtons[i].button);

    // Mientras suena la melodía de bienvenida, el teclado queda deshabilitado.
    if (melodyPlaying) {
      continue;
    }

    if (noteButtons[i].button.pressedEvent) {
      handleNotePress(i);
    }

    if (noteButtons[i].button.releasedEvent) {
      handleNoteRelease(i);
    }
  }

  BleButtonEvent bleEvent;
  while (!melodyPlaying && blePollEvent(bleEvent)) {
    if (bleEvent.buttonIndex >= NUM_BUTTONS) {
      continue;
    }
    if (bleEvent.pressed) {
      handleNotePress(bleEvent.buttonIndex);
    } else {
      handleNoteRelease(bleEvent.buttonIndex);
    }
  }
}
