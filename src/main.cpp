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
//
// Dos modos de aplicación:
//   KEYBOARD -> cada botón toca una nota mientras se lo sostiene (como antes).
//   SONGS    -> cada botón dispara una canción completa (no bloqueante, vía
//               MelodyPlayer); soltar el botón no la corta, sigue sonando.
// Mantener presionado el botón 1 (DO) más de LONG_PRESS_MS alterna entre
// los dos modos.
// ---------------------------------------------------------------------------

enum class AppMode { KEYBOARD, SONGS };

struct NoteButton {
  Button button;
  uint16_t frequency;
  const char *name;
};

static const uint8_t MODE_BUTTON_INDEX = 0;  // DO

static const uint8_t buttonPins[NUM_BUTTONS] = {
    PIN_BUTTON_1, PIN_BUTTON_2, PIN_BUTTON_3, PIN_BUTTON_4};

static NoteButton noteButtons[NUM_BUTTONS] = {
    {Button{}, NOTE_C4, "DO"},
    {Button{}, NOTE_D4, "RE"},
    {Button{}, NOTE_E4, "MI"},
    {Button{}, NOTE_F4, "FA"},
};

static MelodyPlayer melodyPlayer;
static AppMode appMode = AppMode::KEYBOARD;
static int8_t activeNoteIndex = -1;  // -1 = ninguna tecla sostenida (modo teclado)
static bool introDone = false;
static bool wasMelodyPlaying = false;

static unsigned long modeButtonPressStartMs = 0;
static bool modeButtonLongFired = false;

// Corta lo que esté sonando ahora mismo, sea una nota sostenida (teclado)
// o una canción en curso (canciones).
static void stopCurrentSound() {
  if (appMode == AppMode::KEYBOARD) {
    if (activeNoteIndex != -1) {
      buzzerNoteOff();
      activeNoteIndex = -1;
    }
  } else {
    melodyPlayer.stop();
  }
  wasMelodyPlaying = false;
}

static void toggleAppMode() {
  stopCurrentSound();
  appMode = (appMode == AppMode::KEYBOARD) ? AppMode::SONGS : AppMode::KEYBOARD;
  if (appMode == AppMode::KEYBOARD) {
    displayShowIdle();
  } else {
    displayShowSongsIdle();
  }
}

// Un botón físico y un botón virtual (BLE) disparan exactamente lo mismo:
// no importa el origen, sólo el índice (0=DO..3=FA) y el modo actual.
static void handleButtonPress(uint8_t index) {
  if (appMode == AppMode::KEYBOARD) {
    buzzerNoteOn(noteButtons[index].frequency);
    displayShowNote(noteButtons[index].name);
    activeNoteIndex = index;
  } else {
    melodyPlayer.play(songs[index].notes, songs[index].length, SONG_TEMPO_MS);
    displayShowMelody(songs[index].name);
  }
}

static void handleButtonRelease(uint8_t index) {
  if (appMode != AppMode::KEYBOARD) {
    // En modo canciones soltar el botón no corta nada: sigue sonando hasta
    // el final, o hasta que se presione otro botón (u otra vez el mismo).
    return;
  }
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

  if (!introDone) {
    // Mientras suena la melodía de bienvenida, todo lo demás queda
    // deshabilitado (botones ni siquiera se leen).
    if (wasMelodyPlaying && !melodyPlaying) {
      introDone = true;
      displayShowIdle();
    }
    wasMelodyPlaying = melodyPlaying;
    return;
  }

  // Una canción (modo SONGS) terminó sola -> volver a la pantalla de espera
  // de ese modo. (En modo KEYBOARD, melodyPlayer no se usa para notas
  // sueltas, así que esto sólo aplica a canciones completas.)
  if (appMode == AppMode::SONGS && wasMelodyPlaying && !melodyPlaying) {
    displayShowSongsIdle();
  }
  wasMelodyPlaying = melodyPlaying;

  for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
    buttonUpdate(noteButtons[i].button);

    if (noteButtons[i].button.pressedEvent) {
      handleButtonPress(i);
      if (i == MODE_BUTTON_INDEX) {
        modeButtonPressStartMs = millis();
        modeButtonLongFired = false;
      }
    }

    if (i == MODE_BUTTON_INDEX && noteButtons[i].button.state && !modeButtonLongFired) {
      if (millis() - modeButtonPressStartMs >= LONG_PRESS_MS) {
        toggleAppMode();
        modeButtonLongFired = true;
      }
    }

    if (noteButtons[i].button.releasedEvent) {
      handleButtonRelease(i);
    }
  }

  BleButtonEvent bleEvent;
  while (blePollEvent(bleEvent)) {
    if (bleEvent.buttonIndex >= NUM_BUTTONS) {
      continue;
    }
    if (bleEvent.pressed) {
      handleButtonPress(bleEvent.buttonIndex);
    } else {
      handleButtonRelease(bleEvent.buttonIndex);
    }
  }
}
