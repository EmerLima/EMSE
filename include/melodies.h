#pragma once

#include "config.h"
#include "melody_player.h"
#include "notes.h"

// Fragmento del "Himno a la Alegría" (Beethoven), usado como melodía de
// bienvenida al arrancar. Sirve de ejemplo del formato para agregar
// melodías propias: un array de {nota, duración}.
static const MelodyNote demoMelody[] = {
    {NOTE_E4, 4}, {NOTE_E4, 4}, {NOTE_F4, 4}, {NOTE_G4, 4},
    {NOTE_G4, 4}, {NOTE_F4, 4}, {NOTE_E4, 4}, {NOTE_D4, 4},
    {NOTE_C4, 4}, {NOTE_C4, 4}, {NOTE_D4, 4}, {NOTE_E4, 4},
    {NOTE_E4, 4}, {NOTE_D4, 8}, {NOTE_D4, 2},
};

static const size_t demoMelodyLength = sizeof(demoMelody) / sizeof(demoMelody[0]);
static const uint32_t DEMO_MELODY_TEMPO_MS = 600;

// -----------------------------------------------------------------------
// Modo canciones: una melodía completa por botón (todas de dominio
// público / folklore tradicional).
// -----------------------------------------------------------------------

// DO — Cumpleaños Feliz
static const MelodyNote songHappyBirthday[] = {
    {NOTE_G4, 8}, {NOTE_G4, 8}, {NOTE_A4, 4}, {NOTE_G4, 4}, {NOTE_C5, 4}, {NOTE_B4, 2},
    {NOTE_G4, 8}, {NOTE_G4, 8}, {NOTE_A4, 4}, {NOTE_G4, 4}, {NOTE_D5, 4}, {NOTE_C5, 2},
    {NOTE_G4, 8}, {NOTE_G4, 8}, {NOTE_G5, 4}, {NOTE_E5, 4}, {NOTE_C5, 4}, {NOTE_B4, 4}, {NOTE_A4, 2},
    {NOTE_F5, 8}, {NOTE_F5, 8}, {NOTE_E5, 4}, {NOTE_C5, 4}, {NOTE_D5, 4}, {NOTE_C5, 2},
};
static const size_t songHappyBirthdayLength = sizeof(songHappyBirthday) / sizeof(songHappyBirthday[0]);

// RE — Estrellita dónde estás (Twinkle Twinkle Little Star)
static const MelodyNote songTwinkle[] = {
    {NOTE_C4, 4}, {NOTE_C4, 4}, {NOTE_G4, 4}, {NOTE_G4, 4}, {NOTE_A4, 4}, {NOTE_A4, 4}, {NOTE_G4, 2},
    {NOTE_F4, 4}, {NOTE_F4, 4}, {NOTE_E4, 4}, {NOTE_E4, 4}, {NOTE_D4, 4}, {NOTE_D4, 4}, {NOTE_C4, 2},
    {NOTE_G4, 4}, {NOTE_G4, 4}, {NOTE_F4, 4}, {NOTE_F4, 4}, {NOTE_E4, 4}, {NOTE_E4, 4}, {NOTE_D4, 2},
    {NOTE_G4, 4}, {NOTE_G4, 4}, {NOTE_F4, 4}, {NOTE_F4, 4}, {NOTE_E4, 4}, {NOTE_E4, 4}, {NOTE_D4, 2},
    {NOTE_C4, 4}, {NOTE_C4, 4}, {NOTE_G4, 4}, {NOTE_G4, 4}, {NOTE_A4, 4}, {NOTE_A4, 4}, {NOTE_G4, 2},
    {NOTE_F4, 4}, {NOTE_F4, 4}, {NOTE_E4, 4}, {NOTE_E4, 4}, {NOTE_D4, 4}, {NOTE_D4, 4}, {NOTE_C4, 2},
};
static const size_t songTwinkleLength = sizeof(songTwinkle) / sizeof(songTwinkle[0]);

// MI — Martinillo (Frère Jacques)
static const MelodyNote songFrereJacques[] = {
    {NOTE_C4, 4}, {NOTE_D4, 4}, {NOTE_E4, 4}, {NOTE_C4, 4},
    {NOTE_C4, 4}, {NOTE_D4, 4}, {NOTE_E4, 4}, {NOTE_C4, 4},
    {NOTE_E4, 4}, {NOTE_F4, 4}, {NOTE_G4, 2},
    {NOTE_E4, 4}, {NOTE_F4, 4}, {NOTE_G4, 2},
    {NOTE_G4, 8}, {NOTE_A4, 8}, {NOTE_G4, 8}, {NOTE_F4, 8}, {NOTE_E4, 4}, {NOTE_C4, 4},
    {NOTE_G4, 8}, {NOTE_A4, 8}, {NOTE_G4, 8}, {NOTE_F4, 8}, {NOTE_E4, 4}, {NOTE_C4, 4},
    {NOTE_C4, 4}, {NOTE_G4, 4}, {NOTE_C4, 2},
    {NOTE_C4, 4}, {NOTE_G4, 4}, {NOTE_C4, 2},
};
static const size_t songFrereJacquesLength = sizeof(songFrereJacques) / sizeof(songFrereJacques[0]);

// FA — Para Elisa (Beethoven), motivo inicial repetido
static const MelodyNote songFurElise[] = {
    {NOTE_E5, 8}, {NOTE_DS5, 8}, {NOTE_E5, 8}, {NOTE_DS5, 8}, {NOTE_E5, 8}, {NOTE_B4, 8}, {NOTE_D5, 8}, {NOTE_C5, 8}, {NOTE_A4, 4},
    {NOTE_E5, 8}, {NOTE_DS5, 8}, {NOTE_E5, 8}, {NOTE_DS5, 8}, {NOTE_E5, 8}, {NOTE_B4, 8}, {NOTE_D5, 8}, {NOTE_C5, 8}, {NOTE_A4, 4},
    {NOTE_E5, 8}, {NOTE_DS5, 8}, {NOTE_E5, 8}, {NOTE_DS5, 8}, {NOTE_E5, 8}, {NOTE_B4, 8}, {NOTE_D5, 8}, {NOTE_C5, 8}, {NOTE_A4, 2},
};
static const size_t songFurEliseLength = sizeof(songFurElise) / sizeof(songFurElise[0]);

static const uint32_t SONG_TEMPO_MS = 500;

struct SongInfo {
  const MelodyNote *notes;
  size_t length;
  const char *name;
};

static const SongInfo songs[NUM_BUTTONS] = {
    {songHappyBirthday, songHappyBirthdayLength, "Cumple feliz"},
    {songTwinkle, songTwinkleLength, "Estrellita"},
    {songFrereJacques, songFrereJacquesLength, "Martinillo"},
    {songFurElise, songFurEliseLength, "Para Elisa"},
};
