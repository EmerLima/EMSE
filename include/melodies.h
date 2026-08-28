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

// RE — "Jingle 8-bit": composición original, alegre y saltarina, estilo
// videojuego retro genérico (no es de ninguna franquicia existente).
static const MelodyNote song8Bit[] = {
    {NOTE_C5, 16}, {NOTE_E5, 16}, {NOTE_G5, 8},
    {NOTE_C5, 8}, {NOTE_E5, 8}, {NOTE_G5, 8}, {NOTE_E5, 8}, {NOTE_C5, 8}, {NOTE_E5, 8}, {NOTE_G5, 8}, {NOTE_E5, 8},
    {NOTE_D5, 8}, {NOTE_F5, 8}, {NOTE_A5, 8}, {NOTE_F5, 8}, {NOTE_D5, 8}, {NOTE_F5, 8}, {NOTE_A5, 8}, {NOTE_F5, 8},
    {NOTE_G4, 8}, {NOTE_C5, 8}, {NOTE_E5, 8}, {NOTE_G5, 8}, {NOTE_F4, 8}, {NOTE_A4, 8}, {NOTE_C5, 8}, {NOTE_F5, 8},
    {NOTE_G4, 8}, {NOTE_B4, 8}, {NOTE_D5, 8}, {NOTE_G5, 8}, {NOTE_C5, 4}, {NOTE_C5, 4},
};
static const size_t song8BitLength = sizeof(song8Bit) / sizeof(song8Bit[0]);

// Riff original tipo palm-mute en Mi menor, sin asignar por ahora (no es
// ninguna canción existente; queda disponible para otro botón futuro).
static const MelodyNote songDarkRiff[] = {
    {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_G4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8},
    {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_A4, 8}, {NOTE_G4, 8}, {NOTE_E4, 4},
    {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_G4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8},
    {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_A4, 8}, {NOTE_G4, 8}, {NOTE_E4, 2},
};
static const size_t songDarkRiffLength = sizeof(songDarkRiff) / sizeof(songDarkRiff[0]);

// MI — Estrellita dónde estás (Twinkle Twinkle Little Star)
static const MelodyNote songTwinkle[] = {
    {NOTE_C4, 4}, {NOTE_C4, 4}, {NOTE_G4, 4}, {NOTE_G4, 4}, {NOTE_A4, 4}, {NOTE_A4, 4}, {NOTE_G4, 2},
    {NOTE_F4, 4}, {NOTE_F4, 4}, {NOTE_E4, 4}, {NOTE_E4, 4}, {NOTE_D4, 4}, {NOTE_D4, 4}, {NOTE_C4, 2},
    {NOTE_G4, 4}, {NOTE_G4, 4}, {NOTE_F4, 4}, {NOTE_F4, 4}, {NOTE_E4, 4}, {NOTE_E4, 4}, {NOTE_D4, 2},
    {NOTE_G4, 4}, {NOTE_G4, 4}, {NOTE_F4, 4}, {NOTE_F4, 4}, {NOTE_E4, 4}, {NOTE_E4, 4}, {NOTE_D4, 2},
    {NOTE_C4, 4}, {NOTE_C4, 4}, {NOTE_G4, 4}, {NOTE_G4, 4}, {NOTE_A4, 4}, {NOTE_A4, 4}, {NOTE_G4, 2},
    {NOTE_F4, 4}, {NOTE_F4, 4}, {NOTE_E4, 4}, {NOTE_E4, 4}, {NOTE_D4, 4}, {NOTE_D4, 4}, {NOTE_C4, 2},
};
static const size_t songTwinkleLength = sizeof(songTwinkle) / sizeof(songTwinkle[0]);

// MI — melodía propia del usuario
static const MelodyNote songCustom[] = {
    {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_C4, 8}, {NOTE_E4, 8}, {NOTE_G4, 4}, {NOTE_G4, 4},
    {NOTE_C4, 4}, {NOTE_G4, 4}, {NOTE_E4, 8}, {NOTE_A4, 8}, {NOTE_B4, 8}, {NOTE_AS4, 8}, {NOTE_A4, 4},
};
static const size_t songCustomLength = sizeof(songCustom) / sizeof(songCustom[0]);

// Corrida original ascendente/descendente rápida, sin asignar por ahora
// (queda disponible para otro botón futuro).
static const MelodyNote songFastRiff[] = {
    {NOTE_E5, 16}, {NOTE_D5, 16}, {NOTE_C5, 16}, {NOTE_B4, 16}, {NOTE_A4, 16}, {NOTE_G4, 16}, {NOTE_F4, 16}, {NOTE_E4, 16},
    {NOTE_F4, 16}, {NOTE_G4, 16}, {NOTE_A4, 16}, {NOTE_B4, 16}, {NOTE_C5, 16}, {NOTE_D5, 16}, {NOTE_E5, 16}, {NOTE_E4, 4},
    {NOTE_E5, 16}, {NOTE_D5, 16}, {NOTE_C5, 16}, {NOTE_B4, 16}, {NOTE_A4, 16}, {NOTE_G4, 16}, {NOTE_F4, 16}, {NOTE_E4, 16},
    {NOTE_F4, 16}, {NOTE_G4, 16}, {NOTE_A4, 16}, {NOTE_B4, 16}, {NOTE_C5, 16}, {NOTE_D5, 16}, {NOTE_E5, 16}, {NOTE_E4, 2},
};
static const size_t songFastRiffLength = sizeof(songFastRiff) / sizeof(songFastRiff[0]);

// FA — "Riff Pesado": movimiento cromático de vecina, otro riff original.
static const MelodyNote songHeavyRiff[] = {
    {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_F4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_D4, 8}, {NOTE_E4, 8},
    {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_F4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_DS4, 8}, {NOTE_E4, 4},
    {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_F4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_D4, 8}, {NOTE_E4, 8},
    {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_F4, 8}, {NOTE_E4, 8}, {NOTE_E4, 8}, {NOTE_DS4, 8}, {NOTE_E4, 2},
};
static const size_t songHeavyRiffLength = sizeof(songHeavyRiff) / sizeof(songHeavyRiff[0]);

// FA — Para Elisa (Beethoven), motivo inicial repetido. Se deja definida
// por si en el futuro se quiere volver a usar en algún botón.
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
    {song8Bit, song8BitLength, "Jingle 8-bit"},
    {songCustom, songCustomLength, "Mi melodia"},
    {songHeavyRiff, songHeavyRiffLength, "Riff Pesado"},
};
