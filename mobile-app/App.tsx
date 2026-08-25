import React, { useMemo, useState } from "react";
import { SafeAreaView, StatusBar, StyleSheet } from "react-native";
import { PianoBleClient } from "./src/ble";
import ConnectScreen from "./src/ConnectScreen";
import PianoScreen from "./src/PianoScreen";

export default function App() {
  const client = useMemo(() => new PianoBleClient(), []);
  const [connected, setConnected] = useState(false);

  async function handleDisconnect() {
    await client.disconnect();
    setConnected(false);
  }

  return (
    <SafeAreaView style={styles.safeArea}>
      <StatusBar barStyle="dark-content" />
      {connected ? (
        <PianoScreen client={client} onDisconnect={handleDisconnect} />
      ) : (
        <ConnectScreen client={client} onConnected={() => setConnected(true)} />
      )}
    </SafeAreaView>
  );
}

const styles = StyleSheet.create({
  safeArea: { flex: 1, backgroundColor: "#fff" },
});
