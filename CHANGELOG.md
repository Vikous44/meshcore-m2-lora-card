# Changelog

All notable changes to this project are documented in this file.
Format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Added

- MeshCore board variant `firmware/platformio-variant/m2_lora_card/` — copy it
  into a MeshCore checkout's `variants/` directory and build the environment
  `M2_LoRa_Card_companion_radio_usb` (instructions in `firmware/README.md`).
  Pinout derived from the schematic netlist; RF switch control on GP22.
- Prebuilt firmware image `firmware/M2_LoRa_Card_companion_radio_usb.uf2`
  built from that variant — **bench-tested working** on real hardware
  2026-12-26.
- Firmware flashing instructions — SW2 acts as the BOOTSEL button via
  QSPI_SS/R6.
- Board photos in `images/` (top view; installed in a Dell laptop).
- Antenna note in README: dedicated U.FL/IPEX antenna required; the laptop's
  built-in WWAN/4G antennas are not used (different frequency band).

### Changed

- README: removed the status checklist section — it listed aspirational items
  (next revision, compliance) that don't reflect actual project state.
- PCB diagram re-exported as JPG (`documentation/pcbDiagramSimple.jpg`).
- `.gitattributes`: `.uf2`, `.bin`, `.hex`, `.elf` treated as binary.
- README: board photos and block diagram are no longer embedded — the image
  files stay in the repo (`images/`, `documentation/`), just not on the front
  page.
- Firmware flashing guide: noted that a blank board enters BOOTSEL
  (USB boot, `RPI-RP2` drive) automatically on first power-up — no SW2 needed.

### Removed

- Legacy firmware image `firmware/PicoW_companion_radio_usb-busy8-nss1.uf2` —
  superseded by the variant build `M2_LoRa_Card_companion_radio_usb.uf2`
  (bench-tested working 2026-12-26).
- Empty placeholder dirs `hardware/mechanical/` and `hardware/test-results/`
  (references updated in README and `documentation/repo_layout_plan.txt`).

### Planned

- Firmware source + license attribution in repo
- Next PCB revision
- Compliance assessment (868 MHz ISM)

## [0.1.0] - 2026-12-21

### Fixed
- Corrected J1 pinout in README: pin 1 is SWDIO (RP2040 pin 25), pin 3 is
  SWCLK (RP2040 pin 24) — verified against the PCB netlist; J1 is a proper
  SWD debug header (earlier table had the pins transposed).
- Gerber job file (`.gbrjob`) revision field: placeholder "rev?" set to
  "rev. A", matching the schematic title block.

### Added

- Repository structure per `documentation/repo_layout_plan.txt`
- KiCad 10.0.8 project: schematic + 2-layer PCB, M.2 3042 B-key, 30 × 42 mm
  (`hardware/design/kicad/`)
- Gerber package generated 2026-11-12 (`hardware/manufacturing/gerbers/`)
- BOM with Mouser links (`hardware/bom/`)
- Custom Wio-SX1262 symbol / footprint / 3D model library, now with portable
  `${KIPRJMOD}`-relative paths so the project opens from any clone location
- Block diagram, reference datasheets, next-revision notes (`documentation/`)
- CERN-OHL-P v2 license (permissive — free to make, modify and sell)