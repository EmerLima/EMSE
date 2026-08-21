#pragma once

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
