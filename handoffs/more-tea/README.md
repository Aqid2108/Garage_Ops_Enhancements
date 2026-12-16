# Handoff: More Tea (navigation robot)

Snapshot: 2026-12-16. "Untested" means nobody has run it on real hardware. Re-check anything that matters.

## Goal
A Linorobot2-based ROS 2 robot with no LLM: SLAM and odometry, a destination picked on a touchscreen map, return to start, and a door opened by driving to a fixed spot and pushing the button with a hard-coded arm motion. Deadline February 2027. The team starts in week 9 with biweekly meetups.

## Hardware
- Frame: 2020 aluminium extrusion with PETG panels, mecanum wheels, RPLIDAR.
- Motors: JGB37-520, 12 V, 178 rpm (1:56). Supplier reference figures: 0.65 A loaded, 2.4 A stall.
- Compute: Jetson Orin Nano (own supply) and an ESP32-S3 controller linked by USB (micro-ROS).
- Battery: 24 V rail from 18650 cells. A 6S Li-ion pack (25.2 V full) fits; 7S Li-ion (29.4 V) or 8S LiFePO4 (29.2 V) would trip the 28 V cut-off.

## What exists

| Part | Where | State |
|---|---|---|
| Navigation base URDF | [more-tea-in-garage](https://github.com/Aqid2108/more-tea-in-garage) | 9.5 kg modelled. Wheels and RPLIDAR still use steel density. RViz, colcon build and Gazebo untested |
| Dual-arm URDF | [arm-body-ros2](https://github.com/Aqid2108/arm-body-ros2), folder `v2/` | ROS 2 Jazzy + Gazebo Harmonic, 14 joints, masses estimated |
| Neck description (may be this robot's neck, unconfirmed) | [neck_body_description](https://github.com/Aqid2108/neck_body_description) | 3 joints, simulation and motion record/playback. The robot's neck was described as 4 DOF, so check they match |
| PCB 1, power distribution | [navigator_robot_pdu](https://github.com/riley-trinhhaiduong/navigator_robot_pdu), commit 8a44f70 | Reviewed 15 Dec. **Do not route or order** |
| PCB 2, ESP32-S3 controller | Not on GitHub (lead's laptop) | Rev D reviewed 15 Dec. **Do not route yet** |
| Team role folders and weekly tasks | [`more-tea/`](../../more-tea) | Written September 2026 |

## PCB 1: what to fix

Detail and evidence: [reference/more-tea-pdu-review.md](reference/more-tea-pdu-review.md)

Schematic:
1. Q103 (reverse-polarity MOSFET) is not in the power path. Name the F102 pin 2 to Q103 pin 2 wire `+24V_FUSE`, join Q103 pin 3 to `+24VF`, delete D103.
2. Delete R102 (47 ohm to GND): it would dissipate about 13.5 W.
3. Change R125 from 5.1 k to 10 k.
4. Delete the stray D119 far off the sheet.
5. Replace the hierarchical labels `PWR-EN_1` and `PWR-EN_2` with local labels.
6. Change C115 from 10 nF to 33 nF, keep 4.7 nF on the Q102 gate, and scope the start-up.

Board file (a placement draft: no tracks, no outline, out of sync with the schematic):
- 13 parts have pad names that do not match symbol pin numbers (F102, F104, F107, F109, J102, J103, J105, J106, J108, J114 to J117), so those pads have no net.
- C117 and C118 use an 8 mm radial footprint; change to 0805.
- Commit a project footprint library, fix the above, then Update PCB from Schematic and draw an outline.

Decide before ordering:
- 5 V: five fused outputs total 6.75 A against a 3 A buck. Measure the screen's current; above about 2 A continuous, use a 5 to 6 A buck. Add 100 uF.
- 12 V: about 19 A worst case through an XT30 (about 15 A continuous). Consider XT60.
- The e-stop cuts 24 V, so 12 V, 5 V and 3.3 V drop too. Is that wanted?
- 1 oz or 2 oz copper (the U103 footprint does not meet 2 oz limits).

## PCB 2: what to settle

Detail and evidence: [reference/more-tea-pcb2-review.md](reference/more-tea-pcb2-review.md)

Schematic and board agree (88 parts); ERC is clean; DRC shows only unrouted nets and library warnings.
1. **Scope:** the 3 October brief put two TB6612FNG drivers, four encoder ports and a 12 V jack on PCB 2. The handover moved them to PCB 1, which has none of them. Decide where they live.
2. **Dev board power:** the 5V pin is fed from PCB 1 while USB is plugged into the Jetson. Check Espressif's DevKitC-1 schematic for a blocking diode.
3. Before routing: move C7 and C11 next to their pins, move U4 toward the LED row, measure the dev board and breakouts with calipers, confirm CD4017BE (dim at 3.3 V).
4. Commit the KiCad 7 files before first saving them in KiCad 10 (one-way upgrade).

## Bench results (6 and 7 December)
- **H30 IMU works:** 460800 baud 8N1, about 202 Hz, Yesense protocol. Mount flat (Z up) or set the frame transform.
- **Yahboom 4-channel motor board:** 115200 8N1, text commands `$...#`, firmware 1.7.3. All four motors turn. M2 to M4 encoders count; **M1's encoder stays flat under power**.
- Saved board settings (11 encoder lines, reduction 45) do not match the 1:56 motor, so check them.
- Motor direction signs differ between wheels; invert in firmware before using Linorobot2.
- Full log: [reference/more-tea-imu-yahboom-bringup.md](reference/more-tea-imu-yahboom-bringup.md)

## Head and bumper
8-inch 1280x800 HDMI touchscreen on the already-built neck. The head must house a 50 x 70 x 12 mm PCB casing on the neck mount. Floating bumper plates with 5 keyboard switches per side; optional FSR406.

## Open decisions
- Motor driver: TB6612FNG is 1.2 A average, 3.2 A peak, against 2.4 A stall. A 5 A motor fuse was drawn; about 10 A was advised. Measure stall current first.
- ROS version: the packages target Jazzy; the team's reference list links Humble. Pick one before setting up the Jetson.
- Arm servos: STS3215 or STS3250 per joint (the URDF versions differ). Re-check power and URDF values.
- Force sensors: one optional per side (bumper brief) or eight (PCB design).

## Not started (no record)
Frame, head and bumper build; ESP32 firmware; Linorobot2 and Nav2 on the Jetson; garage map; touchscreen destination picker.

## Next tasks to hand out

| Task | Who | They learn |
|---|---|---|
| Fix M1 encoder wiring (try M4's cable on M1) | Electronics member | Fault isolation by swapping |
| PCB 1 schematic fixes 1 to 6 | PCB member A | Net labels, reading ERC |
| PCB 1 footprints and library | PCB member B | Pad number vs pin number |
| Measure dev board and breakouts | Anyone holding the parts | Checking footprints against real parts |
| Build more-tea-in-garage in RViz | ROS member | colcon and URDF |
| Weigh wheels, lidar, panels; update `tools/materials.py` | New member | Mass and inertia |
