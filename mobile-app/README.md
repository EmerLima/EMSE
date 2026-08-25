# Piano ESP32 — app Android + iOS (React Native + Expo)

App para tocar las 4 notas del Piano ESP32-C3 por Bluetooth Low Energy,
como si fueran los botones físicos. Mismo código para las dos
plataformas — las pruebas arrancan por **Android** (build gratis e
instalación directa, sin cuenta paga) y en paralelo se distribuye a
**iOS** por TestFlight (ver más abajo), todo compilado en la nube con
EAS Build, sin necesitar una Mac ni Android Studio.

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
eas login          # cuenta de Expo (gratis)
eas build:configure
```

Para Android no hace falta nada de Apple ni de Google todavía — la
cuenta de Expo alcanza. `eas build:configure` te va a pedir el Apple
Developer Program recién cuando compiles para iOS.

## Android: compilar e instalar (arrancá por acá)

```bash
npm run build:android:apk
```

Compila un **APK** en la nube (perfil `preview` de `eas.json`, pensado
para instalar directo, no para la Play Store). Al terminar, la
terminal te da un link/QR — abrilo desde el celular y descargá el
APK. Si es la primera vez, Android te va a pedir habilitar
**"instalar apps de fuentes desconocidas"** para esa descarga; después
tocás el archivo y se instala como cualquier app.

Cada vez que cambies algo en `mobile-app/`, repetís el mismo comando
para generar una build nueva — no hay revisión ni espera, es gratis y
sin límite de reinstalación (a diferencia de iOS con cuenta gratuita).

Más adelante, si quisieran publicarla en la Play Store en vez de
instalarla a mano, ahí sí hace falta la cuenta de Google Play Console
(pago único de u$s25) y usar el perfil `production` (genera un
`.aab` en vez de `.apk`) — no es necesario para las pruebas.

## iOS: compilar y subir a TestFlight (todo en la nube, sin Mac)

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
(la app genérica de la store). Para iterar rápido sin compilar una
build nueva por cada cambio, generá un *development build* una sola
vez:

```bash
eas build --profile development --platform android   # o --platform ios
```

Instalá esa build una vez (APK directo en Android, TestFlight en
iOS) y después corré `npm start` — la development build se conecta a
tu servidor local de Metro igual que Expo Go, pero con el módulo BLE
real adentro. Sólo hace falta repetir el build si cambiás algo nativo
(por ejemplo, la versión de `react-native-ble-plx`).

## Antes de la primera compilación

Confirmá que la placa esté corriendo el firmware con el módulo BLE
(commit "Add BLE virtual buttons...") y que esté encendida/cerca al
probar — la app sólo se conecta si encuentra un dispositivo anunciado
como `Piano-ESP32`.
