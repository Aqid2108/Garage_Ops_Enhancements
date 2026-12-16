# Pet Bot PCB v2.1: review of the board saved on 25 November (reviewed 15 December)

KiCad DRC and ERC plus schematic-to-board pin comparison, read-only. Nothing tested on hardware.

**This review covers the saved, routed 25 November board** (697 tracks). The board has since been re-placed and its routing removed, so the routing and clearance items need a fresh DRC on whichever layout is taken forward. See the board table in the [handoff](../README.md).

## Must fix
1. **VMOTOR split:** `motor_sw1` pin 2 is on local `/VMOTOR`; U5, U6, C7, C8, C11, C12 are on global `VMOTOR`. Fix in the schematic before Update PCB.
2. **J1 barrel jack not routed:** pad 1 open, old stub 0.085 mm from pad 2, pad 3 shorting a GND via.
3. **10 clearance misses** (0.02 to 0.07 mm) after zone refill: +3V3 near I2C_CH0/CH7, IR8 and IR1 SNS_3V3, `M3_PWMA` at `main_sw1`, USS1, USS3, USS4 +5V, I2C_CH2 pin 4.

## Should fix
- Refill zones before DRC or export; the Gerbers are from 14 November.
- 16 courtyard overlaps: J3/USS1, J6/C14, main_sw1/motor_sw1, J5/R15, USS1/C7, H1/I2C_CH0, IR and I2C connector neighbours.
- MCP23017: nearest 100 nF is 12.85 mm from VDD pin 9.
- 13 starved thermals on GND pads.
- JLCPCB BOM/CPL are stale.
- Leftover `STS 3V3` / `STS 5V` labels and three dangling stubs.

## Checked
U7 stage pin map is right (EN on +5V, pin 4 NC) with C19 and C20 close to the part (saved version).

## Not checked
Motor current capacity (1.0 mm tracks, about 2 A at 1 oz), LDO thermals, fab capability limits, hardware.
