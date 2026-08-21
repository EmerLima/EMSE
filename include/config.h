#pragma once

// ---------------------------------------------------------------------------
// Configuración de pines - ajustar según el cableado real de tu placa.
// Los pines por defecto evitan los "strapping pins" del ESP32-C3
// (GPIO2, GPIO8, GPIO9), que pueden causar problemas de arranque si quedan
// en el estado incorrecto.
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
