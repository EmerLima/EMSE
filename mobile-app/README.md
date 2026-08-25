# Piano ESP32 — app iOS (React Native + Expo)

App para tocar las 4 notas del Piano ESP32-C3 por Bluetooth Low Energy,
como si fueran los botones físicos. Pensada para desarrollarse en
Windows y compilar/distribuir 100% en la nube (sin necesitar una Mac),
usando EAS Build + EAS Submit + TestFlight.

## Cómo funciona

- `src/ble.ts`: cliente BLE (`react-native-ble-plx`). Escanea hasta
  encontrar el dispositivo `"Piano-ESP32"`, se conecta, y escribe un
  byte por cada nota presionada/soltada — mismo protocolo que
  `include/ble.h` del firmware (ver ese archivo si cambian los UUIDs).
- `src/ConnectScreen.tsx`: pantalla de escaneo/conexión.
- `src/PianoScreen.tsx`: 4 botones grandes (DO/RE/MI/FA). Mantener
  presionado = nota sostenida, soltar = corta el sonido (igual que un
  botón físico).

## Setup inicial (una sola vez)

```bash
cd mobile-app
npm install
npm install -g eas-cli
eas login          # con tu Apple ID / cuenta de Expo
eas build:configure
```

`eas build:configure` va a pedir tu **Apple Developer Program**
(la cuenta paga, u$s99/año) para generar los certificados y el
`bundleIdentifier` — usá el mismo que está en `app.json`
(`com.emerlima.pianoesp32`) o cambialo antes si preferís otro.

## Compilar y subir a TestFlight (todo en la nube, sin Mac)

```bash
npm run build:ios     # compila el .ipa en los servers de Expo
npm run submit:ios     # lo sube a TestFlight vía App Store Connect
```

Después, en el iPhone: instalá la app **TestFlight** desde la App
Store, aceptá la invitación (Expo/EAS te la manda automático al
Apple ID asociado a tu cuenta de developer), e instalá "Piano ESP32"
desde ahí. Cada nueva build se actualiza igual, sin cables ni Xcode.

## Probar mientras desarrollás

`react-native-ble-plx` es un módulo nativo: **no funciona en Expo Go**
(la app genérica de la App Store). Para iterar rápido sin esperar una
build completa de EAS cada vez, generá un *development build* una
sola vez:

```bash
eas build --profile development --platform ios
```

Instalá esa build (vía TestFlight, como arriba) y después corré
`npm start` — la development build se conecta a tu servidor local de
Metro igual que Expo Go, pero con el módulo BLE real adentro.

## Antes de la primera compilación

Confirmá que la placa esté corriendo el firmware con el módulo BLE
(commit "Add BLE virtual buttons...") y que esté encendida/cerca al
probar — la app sólo se conecta si encuentra un dispositivo anunciado
como `Piano-ESP32`.
