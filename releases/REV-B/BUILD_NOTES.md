# REV-B build notes

Packaged snapshot of the MeshCore M.2 LoRa card (WWAN-B) — main branch,
2026-12-26.

## Contents

| Path | What |
|---|---|
| `gerbers/` | Full gerber + drill package (KiCad 10.0.8, generated 2026-11-12): F/B copper, mask, paste, silkscreen, edge cuts, PTH/NPTH drill, job file |
| `BOM.txt` | Bill of materials with Mouser links |
| `BOM_digidkey.txt` | Same list, DigiKey |

## Board

- M.2 3042 (30 × 42 mm), B-key, 2-layer
- RP2040 + W25Q32RV flash + Seeed Wio-SX1262 (868 MHz)
- USB 2.0 from the M.2 slot, 3.3 V powered
- Debug: 1×4 1.0 mm SWD header (J1)

## Firmware

Prebuilt, hardware-tested companion-radio image:
`firmware/PicoW_companion_radio_usb-busy8-nss1.uf2` in the repo root
(flashing guide: `firmware/README.md` — SW2 is the BOOTSEL button).

## Manufacturing note

The gerber job file carries the revision field "rev. A" (matching the
schematic title block). This snapshot is published as release **Rev B**.

## License

Hardware: CERN-OHL-P v2 (see `LICENSE` in the repo root).