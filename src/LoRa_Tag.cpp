#include "LoRa_Tag.h"

// ── Constructor ──────────────────────────────────────────────────────────────
LoRa_Tag::LoRa_Tag(Mode mode) : _mode(mode), _M0(0), _M1(0) {}

// ── init ─────────────────────────────────────────────────────────────────────
void LoRa_Tag::init(uint8_t M0, uint8_t M1, uint8_t RX, uint8_t TX) {
  _M0 = M0;
  _M1 = M1;

  pinMode(_M0, OUTPUT);
  pinMode(_M1, OUTPUT);

  // E220 modo normal (transparente) = M0:LOW  M1:LOW
  // Esto aplica tanto para transmisor como receptor.
  // El modo WOR (bajo consumo) requeriría M0/M1 distintos,
  // pero para comunicación continua el modo normal es el correcto.
  digitalWrite(_M0, LOW);
  digitalWrite(_M1, LOW);
  delay(100); // el E220 necesita ~ms para estabilizar el modo

  Serial2.begin(9600, SERIAL_8N1, RX, TX);
  // NOTA: 9600 es el baud-rate por defecto de fábrica del E220.
  //       Si lo cambiaste con el software de configuración, ajusta aquí.
}

// ── available ────────────────────────────────────────────────────────────────
bool LoRa_Tag::available() {
  return Serial2.available() > 0;
}

// ── sendRaw ──────────────────────────────────────────────────────────────────
void LoRa_Tag::sendRaw(const String& data) {
  Serial2.println(data); // agrega '\n' como delimitador de fin de paquete
}

// ── receiveRaw ───────────────────────────────────────────────────────────────
String LoRa_Tag::receiveRaw(uint32_t timeout) {
  uint32_t start = millis();
  String result = "";

  while (millis() - start < timeout) {
    if (Serial2.available()) {
      char c = (char)Serial2.read();
      if (c == '\n') break;   // fin de paquete
      if (c != '\r') result += c;
    }
  }
  return result;
}

// ── _parse ───────────────────────────────────────────────────────────────────
// Formato esperado: "TEMPERATURA:23.50"
TaggedData LoRa_Tag::_parse(const String& raw) {
  TaggedData td;
  td.valid = false;
  td.value = 0.0f;
  memset(td.tag, 0, sizeof(td.tag));

  int sep = raw.indexOf(':');
  if (sep < 1 || sep >= (int)raw.length() - 1) return td; // formato inválido

  String tagStr  = raw.substring(0, sep);
  String valStr  = raw.substring(sep + 1);

  tagStr.trim();
  valStr.trim();

  if (tagStr.length() == 0 || valStr.length() == 0) return td;

  tagStr.toCharArray(td.tag, sizeof(td.tag));
  td.value = valStr.toFloat();
  td.valid = true;
  return td;
}

// ── sendTagged ───────────────────────────────────────────────────────────────
// Transmite un único paquete: "TEMPERATURA:23.50\n"
bool LoRa_Tag::sendTagged(const char* tag, float value) {
  if (_mode != TRANSMITTER) return false;

  String packet = String(tag) + ":" + String(value, 2);
  sendRaw(packet);
  return true;
}

// ── receiveTagged ────────────────────────────────────────────────────────────
// Espera y parsea un paquete "TAG:valor\n"
TaggedData LoRa_Tag::receiveTagged(uint32_t timeout) {
  TaggedData empty;
  empty.valid = false;
  empty.value = 0.0f;
  memset(empty.tag, 0, sizeof(empty.tag));

  if (_mode != RECEIVER) return empty;

  String raw = receiveRaw(timeout);
  if (raw.length() == 0) return empty;

  return _parse(raw);
}