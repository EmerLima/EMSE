import { BleManager, Device } from "react-native-ble-plx";
import { Buffer } from "buffer";

// Debe coincidir exactamente con include/ble.h del firmware.
export const DEVICE_NAME = "Piano-ESP32";
export const SERVICE_UUID = "7a2b0001-1234-4a5b-8c9d-0123456789ab";
export const COMMAND_CHARACTERISTIC_UUID =
  "7a2b0002-1234-4a5b-8c9d-0123456789ab";

export const NOTE_INDEX = {
  DO: 0,
  RE: 1,
  MI: 2,
  FA: 3,
} as const;

export type NoteIndex = (typeof NOTE_INDEX)[keyof typeof NOTE_INDEX];

// bit 7 = presionar/soltar, bits 0-1 = índice de nota.
function encodeCommand(noteIndex: NoteIndex, pressed: boolean): string {
  const byte = (pressed ? 0x80 : 0x00) | noteIndex;
  return Buffer.from([byte]).toString("base64");
}

export class PianoBleClient {
  private readonly manager: BleManager;
  private device: Device | null = null;

  constructor() {
    this.manager = new BleManager();
  }

  // Escanea hasta encontrar el "Piano-ESP32" y avisa por callback.
  // No conecta solo: quien llama decide cuándo conectar con el device
  // recibido (permite, por ejemplo, mostrar una lista si hay más de uno).
  scanForDevice(onDeviceFound: (device: Device) => void): void {
    this.manager.startDeviceScan(null, null, (error, device) => {
      if (error) {
        console.warn("Error de escaneo BLE:", error.message);
        return;
      }
      if (device?.name === DEVICE_NAME) {
        this.manager.stopDeviceScan();
        onDeviceFound(device);
      }
    });
  }

  stopScan(): void {
    this.manager.stopDeviceScan();
  }

  async connect(device: Device): Promise<void> {
    const connected = await device.connect();
    await connected.discoverAllServicesAndCharacteristics();
    this.device = connected;
  }

  async disconnect(): Promise<void> {
    if (this.device) {
      await this.device.cancelConnection();
      this.device = null;
    }
  }

  isConnected(): boolean {
    return this.device !== null;
  }

  async sendNote(noteIndex: NoteIndex, pressed: boolean): Promise<void> {
    if (!this.device) {
      return;
    }
    const value = encodeCommand(noteIndex, pressed);
    await this.device.writeCharacteristicWithoutResponseForService(
      SERVICE_UUID,
      COMMAND_CHARACTERISTIC_UUID,
      value,
    );
  }

  destroy(): void {
    this.manager.destroy();
  }
}
