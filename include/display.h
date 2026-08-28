#pragma once

// Driver de la OLED SH1106 1.3" (I2C). Todas las funciones son de
// ejecución rápida (sólo dibujan y envían el buffer por I2C), pensadas
// para llamarse desde el loop principal sin bloquear el resto del sistema.

void displayInit();
void displayShowBoot();
void displayShowIdle();
void displayShowSongsIdle();
void displayShowNote(const char *noteName);
void displayShowMelody(const char *melodyName);
