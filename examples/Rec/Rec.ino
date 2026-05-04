// ── RECEPTOR ─────────────────────────────────────────────────────────────────
#include "LoRa_Tag.h"

LoRa_Tag lora(RECEIVER);

float temperatura = 0;
float humedad     = 0;

void setup() {
  Serial.begin(115200);
  lora.init();
}

void loop() {
  if (lora.available()) {
    TaggedData d = lora.receiveTagged();

    if (d.valid) {
      // Enrutar valor a la variable correcta según el tag
      if (strcmp(d.tag, "TEMPERATURA") == 0) temperatura = d.value;
      else if (strcmp(d.tag, "HUMEDAD")  == 0) humedad    = d.value;

      Serial.print("["); Serial.print(d.tag);
      Serial.print("] "); Serial.println(d.value);
    }
  }
}