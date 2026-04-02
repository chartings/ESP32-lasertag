#include <Arduino.h>
#include "ESPtag.h"

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn(); // Start the receiver
  Serial.println("MilesTag Receiver Initialized...");
}

void loop() {
  if (irrecv.decode(&results)) {
    decodeMilesTag();
    irrecv.resume(); // Reset to receive the next signal
  }
}