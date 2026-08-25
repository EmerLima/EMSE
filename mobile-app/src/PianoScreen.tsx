import React from "react";
import { StyleSheet, Text, TouchableOpacity, View } from "react-native";
import { NOTE_INDEX, NoteIndex, PianoBleClient } from "./ble";

const NOTES: Array<{ label: string; index: NoteIndex }> = [
  { label: "DO", index: NOTE_INDEX.DO },
  { label: "RE", index: NOTE_INDEX.RE },
  { label: "MI", index: NOTE_INDEX.MI },
  { label: "FA", index: NOTE_INDEX.FA },
];

type Props = {
  client: PianoBleClient;
  onDisconnect: () => void;
};

export default function PianoScreen({ client, onDisconnect }: Props) {
  return (
    <View style={styles.container}>
      <View style={styles.header}>
        <Text style={styles.status}>● Conectado</Text>
        <TouchableOpacity onPress={onDisconnect}>
          <Text style={styles.disconnect}>Desconectar</Text>
        </TouchableOpacity>
      </View>

      <View style={styles.keys}>
        {NOTES.map((note) => (
          <TouchableOpacity
            key={note.index}
            style={styles.key}
            // press-in/press-out imitan sostener/soltar un botón físico:
            // la nota suena mientras el dedo sigue apoyado.
            onPressIn={() => client.sendNote(note.index, true)}
            onPressOut={() => client.sendNote(note.index, false)}
          >
            <Text style={styles.keyLabel}>{note.label}</Text>
          </TouchableOpacity>
        ))}
      </View>
    </View>
  );
}

const styles = StyleSheet.create({
  container: { flex: 1, padding: 20, gap: 20 },
  header: {
    flexDirection: "row",
    justifyContent: "space-between",
    alignItems: "center",
  },
  status: { color: "#16a34a", fontSize: 16, fontWeight: "600" },
  disconnect: { color: "#dc2626", fontSize: 14 },
  keys: { flex: 1, flexDirection: "row", gap: 12 },
  key: {
    flex: 1,
    backgroundColor: "#2563eb",
    borderRadius: 16,
    alignItems: "center",
    justifyContent: "center",
  },
  keyLabel: { color: "white", fontSize: 22, fontWeight: "700" },
});
