#ifndef LORA_TAG_H
#define LORA_TAG_H

#include <Arduino.h>

enum Mode { TRANSMITTER, RECEIVER };

// Estructura de retorno para receiveTagged
struct TaggedData {
  char tag[32];   // nombre del sensor
  float value;    // valor recibido
  bool valid;     // true si el paquete se parseó correctamente
};

class LoRa_Tag {
  private:
    Mode    _mode;
    uint8_t _M0, _M1;

    // Parsea "TAG:3.14" → llena un TaggedData
    TaggedData _parse(const String& raw);

  public:
    LoRa_Tag(Mode mode);

    void init(uint8_t M0 = 18, uint8_t M1 = 19,
              uint8_t RX = 16, uint8_t TX = 17);

    bool available();

    // ── Envío/recepción raw ────────────────────────────────────────────
    void   sendRaw(const String& data);
    String receiveRaw(uint32_t timeout = 2000);

    // ── Tagged ────────────────────────────────────────────────────────
    // Transmisor: sendTagged("temperatura", 23.5)
    bool sendTagged(const char* tag, float value);

    // Receptor: TaggedData d = lora.receiveTagged();
    //           if (d.valid) { ... d.tag ... d.value ... }
    TaggedData receiveTagged(uint32_t timeout = 2000);
};

#endif