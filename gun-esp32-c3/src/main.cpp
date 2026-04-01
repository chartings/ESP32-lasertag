#include <Arduino.h>
#include <IRremote.h>
#include "milesTag.h"


void setup() {
  Serial.begin(9600);
}

void loop() {
  transmitDamage();
}