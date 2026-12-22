# Firmware

Prebuilt firmware image for the card's RP2040.

## Included

| File | Description |
|------|-------------|
| `PicoW_companion_radio_usb-busy8-nss1.uf2` | Companion-radio firmware build for RP2040 over USB; radio pins BUSY=GP8, NSS=GP1 — matches this card's wiring (verified against the netlist) |

Verified properties of the `.uf2` (checked 2026-12-21):

- Valid UF2 container, RP2040 family ID (`0xE48BFF56`)
- RadioLib 7.7.1.0 based; built against the Raspberry Pi Pico W platform
  (contains CYW43 WiFi driver strings — the card itself has no WiFi chip,
  those parts are unused)
- 1,015,808 bytes

**Tested working** on real hardware: card installed in a Dell laptop's M.2 slot.

> **Source & license:** the firmware source is not included in this repo yet —
> origin/attribution to be documented before the repo goes public.

## Flashing — SW2 is the BOOTSEL button

This card has no dedicated BOOTSEL button, but **SW2 is wired as one**: it pulls
QSPI_SS (the RP2040's flash chip-select) to GND through R6 (1 kΩ), with R5
(10 kΩ) as pull-up to 3V3. The RP2040 boot ROM samples QSPI_SS at reset: if it
is low, flash boot is skipped and the chip enters USB boot mode, appearing as
a mass-storage drive.

> **First boot (blank board):** a board with no firmware in flash — e.g. a
> fresh, never-flashed card — enters BOOTSEL (USB boot mode) automatically on
> the first power-up. The boot ROM finds nothing to boot from, so the card
> shows up as the **RPI-RP2** drive on its own; you can drag the `.uf2` onto it
> straight away without holding SW2.

1. Make sure the card is powered (installed in the host, or on the bench supply).
2. Hold **SW2**, press and release **SW1** (RUN/reset), then release SW2.
3. The RP2040 shows up as a USB drive named **RPI-RP2**.
4. Drag & drop the `.uf2` file onto the drive. The card flashes itself and
   reboots automatically.

Recovery works the same way: if the flash image is invalid or missing, the boot
ROM falls back to USB boot after ~0.5 s, so a "bricked" card can always be
re-flashed this way.

Background: RP2040 boot sequence — Raspberry Pi, *Hardware Design with RP2040*
(boot ROM checks QSPI_SS at reset; USB mass-storage boot mode otherwise).