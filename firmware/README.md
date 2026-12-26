# Firmware

Firmware images and build instructions for the card's RP2040.

## What's here

| File | Description |
|------|-------------|
| `M2_LoRa_Card_companion_radio_usb.uf2` | **Recommended image.** Built from the bundled MeshCore board variant (`platformio-variant/m2_lora_card/`) — MeshCore companion-radio-USB firmware with the card's exact pinout compiled in. |
| `PicoW_companion_radio_usb-busy8-nss1.uf2` | Legacy image — MeshCore's official `rpi_picow` (Raspberry Pi Pico W) variant with manual pin edits (BUSY=GP8, NSS=GP1). **Tested working** on hardware 2026-12-21. Kept as a fallback in case the variant build misbehaves. |
| `platformio-variant/m2_lora_card/` | MeshCore board variant for this card — pin definitions and board class derived from the KiCad schematic netlist. See [Building your own firmware](#building-your-own-firmware). |

The firmware is **MeshCore companion-radio-USB**: the RP2040 enumerates over USB
as a CDC serial port, and MeshCore client software on the host talks to the
on-board SX1262 through it.

Verified properties of `M2_LoRa_Card_companion_radio_usb.uf2` (built 2026-12-26):

- Valid UF2 container, RP2040 family ID (`0xE48BFF56`) present
- 1,015,296 bytes; RAM 38.7 %, flash 31.6 % used
- Compile- and link-verified with the bundled variant; **not yet bench-tested**
  on a card — that is why the legacy image above is kept alongside it

Verified properties of `PicoW_companion_radio_usb-busy8-nss1.uf2` (checked 2026-12-21):

- Valid UF2 container, RP2040 family ID (`0xE48BFF56`)
- RadioLib 7.7.1.0 based; built against the Raspberry Pi Pico W platform
  (contains CYW43 WiFi driver strings — the card itself has no WiFi chip,
  those parts are unused)
- 1,015,808 bytes

**Tested working** on real hardware: card installed in a Dell laptop's M.2 slot.

## Building your own firmware

The variant folder in this repo is a standard MeshCore board variant. To build
it yourself:

1. **Get MeshCore** (MIT license):

   ```sh
   git clone https://github.com/meshcore-dev/MeshCore.git
   cd MeshCore
   ```

2. **Copy the variant** from this repo into MeshCore's `variants/` directory —
   i.e. copy the whole `m2_lora_card` folder here
   (`firmware/platformio-variant/m2_lora_card/`) to `MeshCore/variants/m2_lora_card/`.
   MeshCore's `platformio.ini` auto-detects everything under `variants/*/`.

3. **Build** — either way works:

   - **VS Code + PlatformIO IDE**: open the `MeshCore` folder, go to the
     PlatformIO icon → *Project Envs* (or the environment selector in the
     status bar), pick `M2_LoRa_Card_companion_radio_usb`, and hit the build
     checkmark (✓). The UF2 lands in
     `.pio/build/M2_LoRa_Card_companion_radio_usb/firmware.uf2`.
   - **PlatformIO Core CLI**:

     ```sh
     pio run -e M2_LoRa_Card_companion_radio_usb
     ```

   The first build downloads the toolchain and libraries and takes a few
   minutes; subsequent builds are incremental.

4. **Flash** the resulting `firmware.uf2` as described below, or run
   `pio run -e M2_LoRa_Card_companion_radio_usb -t upload` with the board in
   BOOTSEL mode.

### Pin definitions (from the schematic netlist)

The variant wiring is taken from `hardware/design/kicad/wwan_lora_rp2040.kicad_sch`
(the source of truth) and documented in the header of
`platformio-variant/m2_lora_card/platformio.ini`:

| Signal | GPIO | Note |
|---|---|---|
| SX1262 NSS/CS | GP1 | `LORA_CS` |
| SX1262 BUSY | GP8 | |
| SX1262 DIO1 | GP20 | radio interrupt |
| SX1262 RESET | GP15 | |
| SPI SCLK | GP10 | |
| SPI MISO | GP12 | |
| SPI MOSI | GP11 | |
| RF switch control (RF_SW) | GP22 | module's external RF switch; high = receive |

USB uses the RP2040's dedicated USB pins, so there is no conflict with the
radio wiring.

> **Source & license:** the firmware is built from the [MeshCore project](https://github.com/meshcore-dev/MeshCore)
> (MIT license) — this repo ships only the board-variant configuration
> (`platformio-variant/m2_lora_card/`), derived from the card's KiCad netlist
> and MeshCore's variant pattern. Building produces firmware under MeshCore's
> license; MeshCore and its contributors are the source of the firmware code.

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