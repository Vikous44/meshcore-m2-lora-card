# WWAN-B — M.2 LoRa Companion Card (RP2040 + SX1262, 868 MHz)

M.2 (B-key) LoRa card that plugs into an M.2 slot inside a laptop and talks to the
host over USB. Designed as a MeshCore / Meshtastic companion radio — usable with the
Meshy MeshCore app.

![PCB block diagram](documentation/pcbDiagramSimple.png)

## Hardware

| Block            | Part                                            |
|------------------|-------------------------------------------------|
| MCU              | RP2040 (Raspberry Pi SC0914 module)             |
| LoRa transceiver | Seeed Wio-SX1262 (SX1262)                       |
| QSPI flash       | W25Q32RV, 32 Mbit (RP2040 flash)                |
| Host interface   | USB (27 Ω series termination)                   |
| Frequency band   | 868 MHz (EU)                                    |

## Repository layout

```
wwan_B/
├── documentation/
│   ├── BOM.txt, BOM_digidkey.txt   # bill of materials
│   ├── pcbDiagramSimple.drawio/.png # PCB block diagram
│   └── reference/                  # datasheets & reference schematics
├── hardware/
│   ├── gerber/B_B/ (+ B_B.zip)     # Gerber drill/package files, rev B
│   ├── libraries/                  # custom Wio-SX1262 symbol/footprint/3D model
│   └── wwan_lora_rp2040/           # KiCad project (schematic + PCB)
├── firmware/                       # (planned — not added yet)
├── images/
├── future_plan.txt                 # revision notes / TODO for next PCB spin
└── info.txt
```

## Firmware

Not started yet. A `firmware/` directory will be added later — planned: USB CDC
+ SX1262 driver on the RP2040 for MeshCore / Meshtastic.

## Project status

- [x] Schematic & PCB layout (KiCad)
- [x] Gerbers generated (rev B)
- [ ] Firmware
- [ ] Assembled / tested board

## License

TBD.