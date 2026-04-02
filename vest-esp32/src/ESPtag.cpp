#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>
#include "ESPtag.h"

// 1. Configuration
const uint16_t kRecvPin = 14;          // Change to your IR receiver pin
const uint16_t kCaptureBufferSize = 1024;
const uint8_t kTimeout = 15;           // Gap in ms to decide packet is over
IRrecv irrecv(kRecvPin, kCaptureBufferSize, kTimeout, true);
decode_results results;                // The container for captured data

// 2. Protocol Timing Constants (in microseconds)
const uint16_t kRawTick   = 2;         // Multiplier for ESP32 RMT ticks
const uint16_t kHeaderMin = 2000;      // Target 2400us
const uint16_t kOneMin    = 900;       // Target 1200us
const uint16_t kZeroMax   = 800;       // Target 600us

void decodeMilesTag() {
  // rawlen is the count of pulses and spaces. 
  // Header (2) + 8 bits (16) = 18 total pulses/spaces.
  if (results.rawlen < 18) return; 

  // results.rawbuf[1] is the first pulse (Header Mark)
  uint32_t headerTime = results.rawbuf[1] * kRawTick;
  if (headerTime < kHeaderMin) return;

  uint8_t decodedValue = 0;
  
  // Start at index 3: This is the 'Mark' of the first bit.
  // We jump by 2 (+= 2) to skip the 'Spaces' between bits.
  for (uint16_t i = 3; i <= 17; i += 2) {
    uint32_t duration = results.rawbuf[i] * kRawTick;
    
    decodedValue <<= 1; // Shift existing bits left
    if (duration > kOneMin) {
      decodedValue |= 1; // Bit is 1
    }
    // No need for 'else |= 0' because shifting left already adds a 0
  }

  // 3. Unpack the IDs (TT PPPPPP)
  uint8_t teamID   = (decodedValue >> 6) & 0x03;
  uint8_t playerID = (decodedValue & 0x3F);

  Serial.println("-------------------------");
  Serial.printf("PACKET RECEIVED: 0x%02X", decodedValue);
  Serial.printf("Team ID:   %d\n", teamID);
  Serial.printf("Player ID: %d\n", playerID);
}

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