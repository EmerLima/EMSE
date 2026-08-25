#include "ble.h"
#include <NimBLEDevice.h>

// UUIDs propios del servicio "piano BLE". No coinciden con ningún
// servicio estándar; la app debe usar estos mismos valores.
static const char *SERVICE_UUID = "7a2b0001-1234-4a5b-8c9d-0123456789ab";
static const char *COMMAND_CHARACTERISTIC_UUID = "7a2b0002-1234-4a5b-8c9d-0123456789ab";

static QueueHandle_t eventQueue = nullptr;
static volatile bool connected = false;

class ServerCallbacks : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer *server) override {
    connected = true;
  }

  void onDisconnect(NimBLEServer *server) override {
    connected = false;
    // Sin esto, el ESP32 deja de ser visible después de la primera
    // desconexión y la app no podría reconectar.
    NimBLEDevice::startAdvertising();
  }
};

class CommandCallbacks : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic *characteristic) override {
    std::string value = characteristic->getValue();
    if (value.empty() || eventQueue == nullptr) {
      return;
    }

    uint8_t raw = static_cast<uint8_t>(value[0]);
    BleButtonEvent event;
    event.pressed = (raw & 0x80) != 0;
    event.buttonIndex = raw & 0x03;

    // No bloquea: si la cola está llena (loop() no llega a vaciarla),
    // se descarta el evento en vez de trabar la tarea de BLE.
    xQueueSend(eventQueue, &event, 0);
  }
};

void bleBegin(const char *deviceName) {
  // Cola pequeña: alcanza de sobra para eventos de botón, que llegan
  // mucho más lento que la frecuencia del loop principal.
  eventQueue = xQueueCreate(16, sizeof(BleButtonEvent));

  NimBLEDevice::init(deviceName);

  NimBLEServer *server = NimBLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());

  NimBLEService *service = server->createService(SERVICE_UUID);
  // WRITE_NR (write sin respuesta) además de WRITE: menos latencia para
  // presionar/soltar notas en tiempo real, sin esperar el ACK de cada byte.
  NimBLECharacteristic *commandChar = service->createCharacteristic(
      COMMAND_CHARACTERISTIC_UUID,
      NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR);
  commandChar->setCallbacks(new CommandCallbacks());

  service->start();

  NimBLEAdvertising *advertising = NimBLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE_UUID);
  advertising->start();
}

bool bleIsConnected() {
  return connected;
}

bool blePollEvent(BleButtonEvent &outEvent) {
  if (eventQueue == nullptr) {
    return false;
  }
  return xQueueReceive(eventQueue, &outEvent, 0) == pdTRUE;
}
