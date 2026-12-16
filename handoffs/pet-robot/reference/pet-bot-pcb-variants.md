# Pet Bot PCB variants

All KiCad 10, on the lead's laptop (not in this repo). v2.1 is the chosen one.

| Version | Size | What it has |
|---|---|---|
| **v2.1** | 100 x 100 mm | v2 plus MCP23017 (0x20) for 8 IR ports, AP2112K-3.3 sensor rail, 4 ultrasonic ports on GPIO with 10k/20k dividers |
| v3 | 100 x 150 mm | 8 ultrasonic (2x 74HCT4051 mux) and 8 IR built in; kept as an alternative |
| v2 | 100 x 100 mm | TCA9548A with 8 channels, 2 ultrasonic and 2 IR, AP63205 5 V/2 A buck |
| Sensor Expansion | 80 x 62 mm | Add-on mux and expander board for v2 |

## Why v2.1 has four ultrasonic ports
GPIO35 to 37 are used by PSRAM on the N8R8, GPIO19/20 by native USB (GPIO43 is SDA), and GPIO45/46 are strapping pins used only as ECHO inputs.

## Connectors (25 November)
- The 26 pin headers became JST XH (2.50 mm), so mating parts are XHP housings and crimps.
- J1 became a DC barrel jack on the back, under the ESP32 module.
- Track widths: 12 V and VMOTOR 1.0, motor 0.8, 5 V 0.6, 3V3 0.4, signal 0.25 mm. GND pour on both layers.
