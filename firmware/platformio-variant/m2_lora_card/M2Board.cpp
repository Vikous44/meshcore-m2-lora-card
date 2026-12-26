#include "M2Board.h"

#include <Arduino.h>
#include <Wire.h>

void M2Board::begin() {
  startup_reason = BD_STARTUP_NORMAL;

  // No I2C devices on this card (no RTC, no sensors), but keep Wire alive
  // for AutoDiscoverRTCClock probing. The core default pins (GP4/GP5) are
  // unused on the card, so this cannot collide with the radio wiring.
  Wire.begin();

  delay(10);  // give sx1262 some time to power up
}

bool M2Board::startOTAUpdate(const char *id, char reply[]) {
  return false;
}