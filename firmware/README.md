# Firmware

Not started yet — this directory is a placeholder for the planned firmware.

**Plan:** RP2040 firmware providing a USB CDC serial interface to the laptop host and
driving the SX1262 radio (via the Wio-SX1262 module), targeting MeshCore (Meshy app
compatible) and Meshtastic use.

Nothing here yet. When work starts, suggested layout:

```
firmware/
├── src/          # application code
├── boards/       # board-specific config (this card)
└── tools/        # flashing / helper scripts
```