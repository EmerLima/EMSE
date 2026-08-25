#pragma once

#include <Arduino.h>

// Servicio BLE (GATT) que expone los 4 botones como si fueran físicos.
// La app (React Native/CoreBluetooth) escribe un solo byte en la
// característica de comandos:
//   bit 7 (0x80) = 1 -> presionar, 0 -> soltar
//   bits 0-1     = índice de nota (0=DO, 1=RE, 2=MI, 3=FA)
// Ej: 0x80 = presionar DO, 0x00 = soltar DO, 0x81 = presionar RE...
//
// Los eventos llegan por un callback de NimBLE que corre en su propia
// tarea de FreeRTOS (no en loop()). Para no compartir estado sin
// protección, el callback sólo encola el evento; loop() lo consume de
// forma no bloqueante con bleBegin()/blePollEvent().

struct BleButtonEvent {
  uint8_t buttonIndex;
  bool pressed;
};

void bleBegin(const char *deviceName);
bool bleIsConnected();

// Devuelve true y completa outEvent si había un evento encolado.
// No bloquea nunca: si no hay eventos, devuelve false de inmediato.
bool blePollEvent(BleButtonEvent &outEvent);
