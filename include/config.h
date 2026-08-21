#pragma once

// ---------------------------------------------------------------------------
// Configuración de pines - probada con placa ESP32-C3 SuperMini.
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

// --- Pantalla OLED SH1106 1.3" (I2C) ---
#define PIN_I2C_SDA 5
#define PIN_I2C_SCL 6

// --- Buzzer pasivo (controlado por PWM/LEDC) ---
#define PIN_BUZZER 4

// --- Botones (tipo mini-teclado musical) ---
// Cada botón dispara una nota distinta. Usan INPUT_PULLUP: en reposo leen
// HIGH, y al presionarlos leen LOW (activo en bajo).
#define PIN_BUTTON_1 3   // Nota: DO (C4)
#define PIN_BUTTON_2 7   // Nota: RE (D4)
#define PIN_BUTTON_3 10  // Nota: MI (E4)
#define PIN_BUTTON_4 20  // Nota: FA (F4)

#define NUM_BUTTONS 4

// Tiempo de anti-rebote (debounce) en milisegundos
#define DEBOUNCE_MS 25
