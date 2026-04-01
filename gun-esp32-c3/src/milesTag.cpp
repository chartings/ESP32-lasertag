#include "milesTag.h"
#include <IRremote.h>
const uint8_t playerID;
const uint8_t teamID;
const uint8_t kIrLedPin;
IRsend irsend(kIrLedPin);

// MilesTag 2 Protocol Timings
const uint16_t kHeaderMark = 2400;
const uint16_t kHeaderSpace = 600;
const uint16_t kOneMark = 1200;
const uint16_t kZeroMark = 600;
const uint16_t kSpace = 600;
const uint16_t kFreq = 38000;

/**
 * Sends an ESPtag Shot Packet
 */
 void transmitDamage() {
  uint8_t packet = 0;

  //* Pack the bits into a single packet: [T-T-P-P-P-P-P-P]
  packet |= (teamID & 0x03) << 6;
  packet |= (playerID & 0x3F);

  //* number of bits, doubled to account for spaces and add 2 for the header/space
  const uint8_t nbits = 8;
  uint8_t rawData[2 * nbits + 2];
  uint8_t index = 0;

  // Add Header
  rawData[index++] = kHeaderMark;
  rawData[index++] = kHeaderSpace;

  // Add Data Bits (MSB first)
  for (int16_t i = nbits - 1; i >= 0; i--) {
    bool isBitSet = (packet >> i) & 1;
    rawData[index++] = isBitSet ? kOneMark : kZeroMark;
    rawData[index++] = kSpace;
  }

  irsend.sendRaw(rawData, index, kFreq);
  
  Serial.printf("Sent Shot -> Player: %d, Team: %d, Packet: 0x%04X\n", playerID, teamID, packet);
}