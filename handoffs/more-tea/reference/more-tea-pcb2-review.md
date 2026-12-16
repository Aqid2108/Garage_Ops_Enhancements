# PCB 2 (ESP32-S3 controller, Rev D): handover review, 15 December 2026

KiCad ERC and DRC, schematic against board, geometry measurements. Read-only, on a copy; nothing tested on hardware. The KiCad files are not in this repo.

**Schematic and board agree** (88 parts, 0 net differences, ERC clean, DRC shows only 169 unrouted), but the board does less than the 3 October brief gave PCB 2.

## Settle before routing
1. **No motor-driver, encoder or 12 V path.** The brief put a 12 V jack, 2x TB6612FNG, 4 encoder ports and a STBY pull-down on PCB 2. The handover assigns drivers and encoders to PCB 1, which is power only. Only five signals leave the dev board: SDA GPIO8, SCL GPIO9, INT GPIO42, CLK GPIO40, RST GPIO41. Options: (a) put them back on PCB 2 (does not fit 100 x 100 mm as placed), (b) add a GPIO breakout and a separate motor board, (c) off-the-shelf driver modules. The bench is currently using a Yahboom motor board, so (c) may be the interim plan (unconfirmed).
2. **Dev board powered two ways.** PCB 1 feeds the 5V pin while the Jetson is on the dev board's USB. Espressif calls the power options mutually exclusive. Check the DevKitC-1 schematic for a VBUS/5V diode; if none, add a Schottky in the 5 V feed (check LDO headroom) or change the connection.

## Fix before routing
3. Placement was scripted for fit: LED-counter lines are 49 to 77 mm. Move U4 toward the middle of the LED row.
4. Decoupling: C7 is 21.3 mm from U3 pin 16, C11 14.9 mm from J10, C6 12 mm, C4 8.1 mm, C3 7.3 mm. Fix C7 first.
5. Only the dev board's row spacing (22.86 mm) was checked, and not with calipers. Measure length and USB-C position.
6. CD4017B at 3.3 V gives dim LEDs. CD74HC4017E likely has the same pinout (check the datasheet); the brief specified CD4017BE.

## Nits
Antenna keep-out bars pour only (widen if Wi-Fi/BLE is used). Capacitor pitch is 5.00 mm against 5.08 mm in the BOM. Files are KiCad 7 format: commit before saving in KiCad 10.

## Checked and fine
I2C addresses (PCF8574 0x20, ADS1115 0x48 and 0x49, GY-521 0x68), LM1117 pinout, all VDD on 3V3, dev board orientation, nothing under its outline, drill and annular ring against JLCPCB 2-layer limits.

## Not checked
Routing, PCB 1 to J2 pin order, breakout pin orders on real modules, current budget, regulator thermals.

## Split for members
- Scope and power (1, 2): Enhancements lead with the PCB 1 designer.
- Placement (3, 4): reading the ratsnest, decoupling.
- Caliper checks (5): footprint against physical part.
- Routing after those, reviewed by a second member.
