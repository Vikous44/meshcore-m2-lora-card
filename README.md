# MeshCore M.2 LoRa Card (WWAN-B)

![KiCad](https://img.shields.io/badge/KiCad-10.0-F0B428)
![Form factor](https://img.shields.io/badge/form%20factor-M.2%203042%20B--key-blue)
![Band](https://img.shields.io/badge/band-868%20MHz-green)
![MCU](https://img.shields.io/badge/MCU-RP2040%20%2B%20SX1262-lightgrey)
![Firmware](https://img.shields.io/badge/firmware-tested%20on%20hardware-green)
![License](https://img.shields.io/badge/license-CERN--OHL--P--v2-green)

An **M.2 LoRa companion card for laptops**. It plugs into an M.2 slot (B-key)
and talks to the host over USB 2.0 — no internal wiring, no M.2-to-USB adapter
needed. Designed for **MeshCore** (works with the Meshy MeshCore app) and
**Meshtastic**-style mesh networking at **868 MHz** (EU).

## Specifications

| | |
|---|---|
| MCU | Raspberry Pi RP2040 (QFN-56) |
| Flash | W25Q32RV, 32 Mbit serial flash (RP2040 storage) |
| Radio | Seeed Wio-SX1262 module (SX1262), 868 MHz |
| Host interface | USB 2.0 via M.2 edge (27 Ω series termination) |
| Power | 3.3 V from the M.2 slot |
| Form factor | M.2 3042 (30 × 42 mm), B-key |
| PCB | 2-layer, generated with KiCad 10.0.8 |
| Debug | 1×4 1.0 mm header (see pinout below) |

## Connectivity

The card uses only the USB 2.0 + power pins of the M.2 B-key edge; all PCIe,
SATA, UIM/SIM and control pins are left unconnected.

**J2 — M.2 3042 B-key edge connector (used pins):**

| M.2 pin(s) | Signal | Connection |
|---|---|---|
| 2, 4, 70, 72, 74 | +3.3 V | Slot power rail |
| 3, 5, 11, 27, 33, 39, 45, 51, 57, 71, 73 | GND | Ground |
| 7 | USB_D+ | → 27 Ω (R3) → RP2040 `USB_DP` |
| 9 | USB_D− | → 27 Ω (R2) → RP2040 `USB_DM` |

**J1 — 1×4 header, 1.0 mm pitch (SWD debug / power access):**

| Pin | Net | Notes |
|---|---|---|
| 1 | SWDIO | RP2040 pin 25 |
| 2 | GND | |
| 3 | SWCLK | RP2040 pin 24 |
| 4 | +3.3 V | |

### Antenna

The SX1262 module brings RF out on its own U.FL (IPEX) connector. The card does
**not** use the laptop's built-in WWAN/4G antennas — and shouldn't: 868 MHz
LoRa is far from the cellular bands those antennas are tuned for. Attach a
dedicated 868 MHz antenna (U.FL pigtail + whip/patch) to the module's connector.

## Repository layout

```
├── README.md / CHANGELOG.md
├── firmware/                  # UF2 images + MeshCore build variant + flashing guide
├── hardware/
│   ├── design/kicad/          # KiCad 10 project + custom Wio-SX1262 library
│   ├── bom/                   # bill of materials (Mouser)
│   └── manufacturing/gerbers/ # gerber + drill package (generated 2026-11-12)
├── documentation/
│   ├── README.md              # index — where everything lives
│   ├── pcbDiagramSimple.*     # block diagram (drawio + jpg)
│   ├── repo_layout_plan.txt   # rationale for this structure
│   └── reference/             # datasheets & reference schematic
├── compliance/                # reserved (868 MHz ISM assessment)
└── releases/                  # reserved (REV-A/, REV-B/ snapshots)
```

## Opening the project

1. Install **KiCad 10.0** or newer.
2. Open `hardware/design/kicad/wwan_lora_rp2040.kicad_pro`.
3. The custom `wio-sx1262` symbol and footprint libraries load automatically —
   all library paths are `${KIPRJMOD}`-relative, so the project works from any
   clone location.

## Manufacturing

Gerbers (KiCad 10.0.8, 2026-11-12) are in `hardware/manufacturing/gerbers/`
(F/B copper, mask, paste, silkscreen, edge cuts, PTH/NPTH drill, plus the
original `B_B.zip` package kept locally). Board: 30 × 42 mm, M.2 B-key notch,
2-layer. Order the BOM from `hardware/bom/`.

## Firmware

Two prebuilt companion-radio firmware images are included:

- `M2_LoRa_Card_companion_radio_usb.uf2` — built from the bundled MeshCore
  board variant (`firmware/platformio-variant/m2_lora_card/`) with this card's
  exact pinout, including the GP22 RF-switch control. Compile-verified; not
  yet bench-tested.
- `PicoW_companion_radio_usb-busy8-nss1.uf2` — built from MeshCore's official
  Pico W variant with manual pin edits (BUSY=GP8, NSS=GP1). **Tested working
  on this hardware** (Dell laptop, card in the M.2 slot). Kept as a fallback.

You can also build your own firmware from the bundled variant — instructions
in [`firmware/README.md`](firmware/README.md). Short flashing version:
**SW2 is the BOOTSEL button** (pulls QSPI_SS low through R6) — hold SW2,
pulse SW1, drop the `.uf2` onto the `RPI-RP2` drive.

The firmware is built from the [MeshCore project](https://github.com/meshcore-dev/MeshCore)
(MIT license); this repo ships the board-variant configuration.

## Status

- [x] Schematic & PCB layout (KiCad 10)
- [x] Gerber package generated
- [x] Firmware — prebuilt image included, tested working (Dell laptop)
- [x] MeshCore board variant — build your own firmware
  (`firmware/platformio-variant/m2_lora_card/`)
- [x] First assembled & tested board
- [ ] Next PCB revision
- [ ] Compliance assessment (868 MHz ISM)

## Author

Viktor Kašný — hardware design. Contributions/issues welcome once the repo goes public.

## License

Licensed under the **CERN Open Hardware Licence Version 2 - Permissive (CERN-OHL-P)** — see [LICENSE](LICENSE).

In plain terms: you are free to use, modify, manufacture and **sell** boards
based on this design, including commercially. The only conditions are the ones
in the licence (keep the copyright and licence notices with redistributed
design files). An express patent grant is included.