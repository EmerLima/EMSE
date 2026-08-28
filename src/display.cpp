#include "display.h"
#include "config.h"

#include <U8g2lib.h>
#include <Wire.h>

// Modo "full buffer" por I2C por hardware. El SH1106 tiene 132x64 px de
// controlador pero el panel de 1.3" visible es de 128x64: U8g2 ya
// centra el contenido automáticamente para este tipo de display.
static U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

void displayInit() {
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  u8g2.begin();
  u8g2.setBusClock(400000);
}

void displayShowBoot() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB10_tr);
  u8g2.drawStr(4, 28, "Piano ESP32-C3");
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(20, 48, "Iniciando...");
  u8g2.sendBuffer();
}

void displayShowIdle() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(14, 20, "Modo teclado");
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(2, 40, "Presiona un boton");
  u8g2.drawStr(2, 54, "Mantene DO: canciones");
  u8g2.sendBuffer();
}

void displayShowSongsIdle() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(4, 20, "Modo canciones");
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(2, 40, "Presiona un boton");
  u8g2.drawStr(2, 54, "Mantene DO: teclado");
  u8g2.sendBuffer();
}

void displayShowNote(const char *noteName) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_logisoso28_tr);
  u8g2.drawStr(38, 42, noteName);
  u8g2.sendBuffer();
}

void displayShowMelody(const char *melodyName) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(2, 24, "Reproduciendo:");
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(2, 46, melodyName);
  u8g2.sendBuffer();
}
