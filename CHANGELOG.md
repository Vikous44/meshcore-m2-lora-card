# Changelog

All notable changes to this project are documented in this file.
Format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Planned

- Firmware: USB CDC + SX1262 driver for MeshCore / Meshtastic on the RP2040
- Next PCB revision (see `documentation/next_revision_notes.md`)
- First assembled & tested board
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