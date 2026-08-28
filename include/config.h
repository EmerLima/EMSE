#pragma once

// ---------------------------------------------------------------------------
// Configuración de pines - probada con placa ESP32-C3 SuperMini.
//
// Pinout físico de la SuperMini (header de 8+8 pines, USB-C como referencia
// de orientación):
//   Lado izquierdo (de arriba hacia abajo): 5V, GND, 3V3, 4, 3, 2, 1, 0
//   Lado derecho   (de arriba hacia abajo): 21, 20, 10, 9, 8, 7, 6, 5
//
// Elegidos a propósito para que el cableado quede lo más lineal posible:
//   - La OLED usa GND, 3V3, GPIO4 y GPIO3: son 4 pines CONSECUTIVOS del lado
//     izquierdo, sin saltos.
//   - El buzzer y los 4 botones usan GPIO20, 10, 7, 6 y 5, todos del lado
//     derecho, con un único salto obligado (GPIO9 y GPIO8 se evitan).
//
// Se evitan a propósito:
//   GPIO2, GPIO8, GPIO9  -> strapping pins del ESP32-C3 (afectan el modo de
//                           arranque). En la SuperMini, además, GPIO8 tiene
//                           el LED azul integrado y GPIO9 el botón BOOT.
//   GPIO18, GPIO19       -> USB nativo (no vienen expuestos en el header de
//                           la SuperMini; se usan para el Serial por USB-C).
//
// Si usás otra placa ESP32-C3, ajustá estos valores según su pinout.
// ---------------------------------------------------------------------------

// --- Pantalla OLED SH1106 1.3" (I2C) --- lado izquierdo, junto a 3V3/GND
#define PIN_I2C_SDA 4
#define PIN_I2C_SCL 3

// --- Buzzer pasivo (controlado por PWM/LEDC) --- lado derecho, primer pin
#define PIN_BUZZER 20

// --- Botones (tipo mini-teclado musical) --- lado derecho, en orden
// Cada botón dispara una nota distinta. Usan INPUT_PULLUP: en reposo leen
// HIGH, y al presionarlos leen LOW (activo en bajo).
#define PIN_BUTTON_1 10  // Nota: DO (C4)
#define PIN_BUTTON_2 7   // Nota: RE (D4)
#define PIN_BUTTON_3 6   // Nota: MI (E4)
#define PIN_BUTTON_4 5   // Nota: FA (F4)

#define NUM_BUTTONS 4

// Tiempo de anti-rebote (debounce) en milisegundos
#define DEBOUNCE_MS 25

// Mantener presionado el botón 1 (DO) por este tiempo alterna entre
// modo teclado y modo canciones.
#define LONG_PRESS_MS 1200
