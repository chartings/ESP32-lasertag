#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>
#include "ESPtag.cpp"
extern void decodeMilesTag();

extern IRrecv irrecv(uint16_t kRecvPin, uint16_t kCaptureBufferSize, uint8_t kTimeout);
extern decode_results results;                // The container for captured data