# Documentation index

Where things live — and what's still to come.

## Available now

| Topic | Where |
|---|---|
| Overview, specs, pinouts, status | [`../README.md`](../README.md) |
| Block diagram | [`pcbDiagramSimple.jpg`](pcbDiagramSimple.jpg) (editable source: `pcbDiagramSimple.drawio`) |
| Bill of materials | [`../hardware/bom/BOM.txt`](../hardware/bom/BOM.txt) (Mouser links; `BOM_digidkey.txt` is the same list) |
| Gerbers / drill | [`../hardware/manufacturing/gerbers/`](../hardware/manufacturing/gerbers/) (KiCad 10.0.8, generated 2026-11-12) |
| KiCad project | [`../hardware/design/kicad/`](../hardware/design/kicad/) — open `wwan_lora_rp2040.kicad_pro` with KiCad 10+ |
| Custom library | [`../hardware/design/kicad/libraries/`](../hardware/design/kicad/libraries/) — Wio-SX1262 symbol/footprint/3D, `${KIPRJMOD}`-relative |
| Reference datasheets | [`reference/`](reference/) — RP2040 (Pico), W25Q32, reference schematic |
| Firmware | [`../firmware/`](../firmware/README.md) — prebuilt UF2 (tested working), flashing guide |
| Known issues for next spin | [`next_revision_notes.md`](next_revision_notes.md) |
| Repo structure rationale | [`repo_layout_plan.txt`](repo_layout_plan.txt) |

## Planned (not written yet)

- `architecture.md` — system block-level description (USB host ↔ RP2040 ↔ SX1262)
- `electrical-design.md` — power tree, USB termination, flash interface details
- `pinout.md` — full M.2 pin map incl. unconnected pins
- `assembly.md` — hand-assembly / rework notes
- `troubleshooting.md` — bring-up checklist
- `../compliance/` — 868 MHz ISM (EN 300 220) assessment

If you contribute and fill one of these in, move it to the table above.