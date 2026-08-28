# Piano ESP32-C3 — OLED + Botones + Buzzer

Mini-teclado musical embebido con dos modos: **teclado** (cada botón toca
una nota mientras se lo sostiene) y **canciones** (cada botón dispara una
melodía completa). Una pantalla OLED SH1106 de 1.3" muestra qué está
sonando, y el sonido sale por un buzzer pasivo (PWM/LEDC). Al arrancar
reproduce una melodía de bienvenida a modo de demo. También expone un
servicio BLE para tocar las mismas 4 notas/canciones desde una app de
celular (ver [BLE](#ble-botones-virtuales) más abajo).

## Hardware

| Componente              | Notas                                             |
|--------------------------|----------------------------------------------------|
| ESP32-C3 **SuperMini**   | El pinout por defecto está probado con esta placa. Otras placas C3 también sirven, ajustando pines. |
| OLED SH1106 1.3" (I2C)   | 128x64 px, 4 pines (VCC, GND, SDA, SCL)            |
| Buzzer **pasivo**        | Necesario para generar tonos variables (PWM)       |
| 4x pulsadores táctiles 6x6mm | Uno por nota                                   |

## Conexionado (por defecto, ver `include/config.h`)

Pinout elegido para que el cableado quede lo más lineal posible: la OLED
usa 4 pines **consecutivos** del lado izquierdo del header (GND, 3V3,
GPIO4, GPIO3), y el buzzer + los 4 botones usan el lado derecho, con un
único salto obligado (los pines de arranque GPIO9/GPIO8).

| Señal         | Pin ESP32-C3 | Lado header |
|---------------|--------------|-------------|
| OLED GND      | GND          | izquierdo   |
| OLED VCC      | 3V3          | izquierdo   |
| OLED SDA      | GPIO4        | izquierdo   |
| OLED SCL      | GPIO3        | izquierdo   |
| Buzzer        | GPIO20       | derecho     |
| Botón 1 (DO)  | GPIO10       | derecho     |
| Botón 2 (RE)  | GPIO7        | derecho     |
| Botón 3 (MI)  | GPIO6        | derecho     |
| Botón 4 (FA)  | GPIO5        | derecho     |

Los botones usan `INPUT_PULLUP`: van del pin a GND, sin resistencia externa.
Los pines evitan los *strapping pins* del C3 (GPIO2, GPIO8, GPIO9) y los
pines de USB nativo (GPIO18/19), que en la SuperMini no están expuestos en
el header (GPIO8 tiene el LED azul integrado, GPIO9 el botón BOOT). Si tu
placa usa otro mapeo de pines, sólo hace falta tocar `include/config.h`.

## Modos: teclado y canciones

Mantener presionado el **botón 1 (DO)** más de 1.2 segundos alterna entre
los dos modos (definido en `LONG_PRESS_MS`, `include/config.h`):

- **Teclado** (el de siempre): cada botón toca su nota mientras se lo
  sostiene, y se corta al soltar.
- **Canciones**: cada botón dispara una melodía completa y no bloqueante.
  Soltar el botón no la corta — sigue sonando sola hasta el final, o hasta
  que se presiona otro botón (ahí arranca esa canción nueva, cortando la
  anterior).

| Botón | Nota (teclado) | Canción |
|---|---|---|
| 1 (DO) | DO | Cumpleaños Feliz |
| 2 (RE) | RE | Jingle 8-bit (original) |
| 3 (MI) | MI | Riff Veloz (original) |
| 4 (FA) | FA | Riff Pesado (original) |

Las canciones 2-4 son composiciones propias — un jingle alegre estilo
videojuego retro y dos riffs con onda metalera (tono menor, ritmo tipo
palm-mute) — no son transcripciones de canciones existentes, para no
reproducir material con copyright.

La pantalla siempre muestra en qué modo estás y cómo volver al otro. Las
melodías están en `include/melodies.h` — agregar una nueva es sólo sumar
un array de `{nota, duración}` más una entrada en el array `songs`.

## Arquitectura (sistema embebido: superloop no bloqueante)

```
include/          Headers públicos de cada módulo (drivers + app)
  config.h        Pines y constantes de hardware
  notes.h         Frecuencias de notas musicales
  button.h        Debounce no bloqueante
  buzzer.h        Driver PWM/LEDC de bajo nivel (noteOn/noteOff)
  melody_player.h Reproductor de melodías no bloqueante
  display.h       Driver de la OLED (U8g2)
  melodies.h       Melodía de bienvenida + las 4 canciones del modo canciones
  ble.h           Servidor BLE: botones virtuales por GATT
src/               Implementación de cada módulo
  main.cpp         setup()/loop(): arma el superloop
```

**Regla de oro:** nada bloquea. Ningún módulo usa `delay()`; todos
guardan su propio estado y deciden qué hacer en cada vuelta de `loop()`
comparando contra `millis()`. Esto es lo que permite, por ejemplo, que los
botones se seguan leyendo con baja latencia mientras suena una nota o una
melodía.

- **`button.h/.cpp`**: máquina de estados de debounce. Expone eventos de
  flanco (`pressedEvent`/`releasedEvent`) que se consumen una sola vez por
  transición.
- **`buzzer.h/.cpp`**: driver mínimo (HAL) sobre el periférico LEDC del
  ESP32. Sólo sabe encender/apagar un tono a una frecuencia; no conoce
  duraciones ni melodías.
- **`melody_player.h/.cpp`**: capa de aplicación construida sobre el driver
  del buzzer. Reproduce un array de `MelodyNote` avanzando nota por nota de
  forma no bloqueante (máquina de estados NOTE/GAP).
- **`display.h/.cpp`**: wrapper fino sobre U8g2 con funciones de alto nivel
  (`displayShowNote`, `displayShowIdle`, etc.) para que `main.cpp` no
  dependa directamente de la librería gráfica.
- **`ble.h/.cpp`**: servidor BLE (NimBLE) con un botón virtual por
  característica GATT. El callback de escritura corre en la tarea de BLE,
  no en `loop()`: sólo encola el evento en una cola de FreeRTOS, que
  `main.cpp` vacía de forma no bloqueante en cada vuelta.

## BLE (botones virtuales)

El ESP32-C3 usa su radio integrada (no hace falta hardware extra) y
anuncia el dispositivo como **`Piano-ESP32`**.

| | UUID |
|---|---|
| Servicio          | `7a2b0001-1234-4a5b-8c9d-0123456789ab` |
| Característica (WRITE) | `7a2b0002-1234-4a5b-8c9d-0123456789ab` |

Protocolo: un solo byte por escritura.

```
bit 7 (0x80) = 1 presionar / 0 soltar
bits 0-1     = índice de nota: 0=DO, 1=RE, 2=MI, 3=FA

0x80 -> presionar DO   0x00 -> soltar DO
0x81 -> presionar RE   0x01 -> soltar RE
0x82 -> presionar MI   0x02 -> soltar MI
0x83 -> presionar FA   0x03 -> soltar FA
```

Un botón virtual se comporta exactamente igual que uno físico (mismo
código en `main.cpp`), incluyendo el modo activo: en modo teclado
sostener/soltar toca/corta la nota, en modo canciones dispara la melodía
de ese botón. Mientras suena la melodía de bienvenida al arrancar, los
eventos BLE (y los botones físicos) se ignoran; una vez terminada, quedan
libres — incluso para interrumpir una canción en curso y arrancar otra.

## Compilar y flashear (PlatformIO)

```bash
pio run                # compilar
pio run -t upload      # compilar y flashear
pio device monitor      # monitor serie
```

## App de celular (opcional)

En `mobile-app/` hay una app React Native/Expo para iOS que se conecta
por BLE y toca las 4 notas como si fueran botones físicos. Ver
[`mobile-app/README.md`](mobile-app/README.md) para el setup (pensado
para desarrollar desde Windows, compilando y distribuyendo por
TestFlight sin necesitar una Mac).

## Próximos pasos posibles

- Agregar más notas/octavas si se suman más botones.
- Guardar melodías grabadas por el usuario (secuencia de notas + tiempos)
  en flash (NVS/Preferences) para reproducirlas después.
- Modo "grabación": un botón extra para grabar/reproducir lo tocado.
