#include <Arduino.h>
#include <LoRa.h>

// Set LoRa parameters to match your network
#define LORA_SS 18
#define LORA_RST 14
#define LORA_DIO0 26
#define LORA_FREQ 433E6 // Set to 433 MHz

void setup() {
  Serial.begin(115200);
  while (!Serial);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
  Serial.println("LoRa Repeater Ready");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    // Read the incoming packet
    uint8_t buf[256];
    int len = 0;
    while (LoRa.available() && len < sizeof(buf)) {
      buf[len++] = LoRa.read();
    }

    // Optionally print the packet
    Serial.print("Relaying packet of length ");
    Serial.println(len);

    // Relay the packet
    LoRa.beginPacket();
    LoRa.write(buf, len);
    LoRa.endPacket();
  }
}