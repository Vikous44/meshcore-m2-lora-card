# Next-revision notes

> Translated from the original Czech notes (`future_plan.txt`, preserved in git history).

## Schematic

1. Wire up the **NRST** pin so the radio can be hardware-reset.

## PCB — planned as a completely new revision

Goal: shorten the ground returns and make the board cleaner.

1. **Clearances / blocking.** C3 sits 32.8 mm (air wire) from the power pad of flash
   U2, and C15 sits 13.7 mm from the power pad of the radio. Move both close to their
   respective pins and shorten the ground return.
   - QSPI_SD3 trace vs. C8: 0.125 mm spacing against the default 0.20 mm rule.
   - J1 and some contact pads of edge connector J2: 0.15 mm.
   - For the J2 contact pads, define a local clearance rule based on the connector
     geometry and the fab's capabilities.
2. **Fix the GND mesh.**