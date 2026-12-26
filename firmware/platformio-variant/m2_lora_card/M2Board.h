#pragma once

#include <Arduino.h>
#include <MeshCore.h>
#include <helpers/KeyValueStore.h>

/*
 * M.2 LoRa companion card (RP2040 + Seeed Wio-SX1262, EU868).
 * Powered from the M.2 slot (3.3 V) - no battery, no battery ADC and no
 * user LED, so getBattMilliVolts() reports 0 and the board always reports
 * itself as externally powered.
 *
 * SW2 doubles as the BOOTSEL button (pulls QSPI_SS low through R6),
 * SW1 is the RUN/reset button and J1 is an SWD header.
 */
class M2Board : public mesh::MainBoard {
protected:
  uint8_t startup_reason;

public:
  void begin();
  uint8_t getStartupReason() const override { return startup_reason; }

  void attachDynamicPrefs(KeyValueStore* prefs) { }  // no-op

  uint16_t getBattMilliVolts() override { return 0; }  // slot-powered, no battery

  bool isExternalPowered() override { return true; }   // always powered from the M.2 slot

  const char *getManufacturerName() const override { return "M.2 LoRa Card"; }

  void reboot() override { rp2040.reboot(); }

  bool startOTAUpdate(const char *id, char reply[]) override;
};