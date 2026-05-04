// ── TRANSMISOR ───────────────────────────────────────────────────────────────
#include "LoRa_Tag.h"

LoRa_Tag lora(TRANSMITTER);

float temp = 23.5;
float hum  = 60.1;

void setup() {
  Serial.begin(115200);
  lora.init(); // M0=18, M1=19, RX=16, TX=17 (por defecto)
}

void loop() {
  lora.sendTagged("TEMPERATURA", temp);
  delay(500);
  lora.sendTagged("HUMEDAD", hum);
  delay(2000);
  temp++;
  hum++;
}