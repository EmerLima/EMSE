import React, { useEffect, useState } from "react";
import {
  ActivityIndicator,
  PermissionsAndroid,
  Platform,
  StyleSheet,
  Text,
  TouchableOpacity,
  View,
} from "react-native";
import { Device } from "react-native-ble-plx";
import { DEVICE_NAME, PianoBleClient } from "./ble";

// Android 12+ requiere estos permisos en tiempo de ejecución para
// escanear/conectar por BLE. iOS los pide solo con el Info.plist
// (NSBluetoothAlwaysUsageDescription), sin código extra acá.
async function ensureAndroidPermissions(): Promise<boolean> {
  if (Platform.OS !== "android") {
    return true;
  }
  const results = await PermissionsAndroid.requestMultiple([
    PermissionsAndroid.PERMISSIONS.BLUETOOTH_SCAN,
    PermissionsAndroid.PERMISSIONS.BLUETOOTH_CONNECT,
  ]);
  return Object.values(results).every(
    (result) => result === PermissionsAndroid.RESULTS.GRANTED,
  );
}

type Props = {
  client: PianoBleClient;
  onConnected: (device: Device) => void;
};

export default function ConnectScreen({ client, onConnected }: Props) {
  const [scanning, setScanning] = useState(false);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    return () => client.stopScan();
  }, [client]);

  async function handleScan() {
    setError(null);
    const permitted = await ensureAndroidPermissions();
    if (!permitted) {
      setError("Se necesitan permisos de Bluetooth para continuar.");
      return;
    }

    setScanning(true);
    client.scanForDevice(async (device) => {
      try {
        await client.connect(device);
        onConnected(device);
      } catch (err) {
        setError("No se pudo conectar. Probá de nuevo.");
      } finally {
        setScanning(false);
      }
    });
  }

  return (
    <View style={styles.container}>
      <Text style={styles.title}>Piano ESP32-C3</Text>
      <Text style={styles.subtitle}>
        Buscando el dispositivo "{DEVICE_NAME}"
      </Text>

      {scanning ? (
        <ActivityIndicator size="large" style={styles.spinner} />
      ) : (
        <TouchableOpacity style={styles.button} onPress={handleScan}>
          <Text style={styles.buttonText}>Buscar y conectar</Text>
        </TouchableOpacity>
      )}

      {error && <Text style={styles.error}>{error}</Text>}
    </View>
  );
}

const styles = StyleSheet.create({
  container: {
    flex: 1,
    alignItems: "center",
    justifyContent: "center",
    padding: 24,
    gap: 16,
  },
  title: { fontSize: 24, fontWeight: "700" },
  subtitle: { fontSize: 14, color: "#666", textAlign: "center" },
  spinner: { marginTop: 24 },
  button: {
    backgroundColor: "#2563eb",
    paddingVertical: 14,
    paddingHorizontal: 28,
    borderRadius: 12,
    marginTop: 24,
  },
  buttonText: { color: "white", fontSize: 16, fontWeight: "600" },
  error: { color: "#dc2626", marginTop: 16, textAlign: "center" },
});
