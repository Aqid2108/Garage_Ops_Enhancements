# Microduck on STS3215 (7.4 V): design summary (8 November 2026)

Design level only. Nothing printed, trained or run on hardware. The design package files (CAD, simulation, RL task, firmware patch) are **not in this repo**.

## Result
15x STS3215 fit only in a robot about 1.5x the original size (about 37.5 cm, 2.1 kg). The XL330 policy cannot be reused. **Servo speed, not torque, is the main risk:** 6.1 rad/s no-load against 20.2 for the original.

- MuJoCo static stand: peak knee torque 0.26 N.m, about 13% of datasheet stall; tilt 0.72 deg. Walking was not simulated.
- Servo pockets, horn adapters and brackets are **not** redesigned.
- RL variant passes a syntax check only; never imported into mjlab.
- Firmware patch against `fanhao375/microduck` branch `feetech`: builds and unit tests pass, never run on a servo. The Feetech bus has no IMU, so an IMU reader is still needed.
- Open Duck Mini v2 is an existing STS3215 duck of similar size, if a working one is needed sooner.
- Mesh licence: CC BY-NC-SA 4.0.

## Gates
| Gate | Work | Skill taught |
|---|---|---|
| 0 | 6 to 7 servos and adapter; one leg on a stand | Feetech register map |
| 1 | Redesign one leg's pockets on the vendor STEP; fit-check | FDM tolerance |
| 2 | Sweep gain, current cap and delay; go/no-go | RL training basics |
| 3 | Full print and wiring, only if gate 2 passes | Power and assembly |
| 4 | IMU reader, sim-to-real tuning | Sim-to-real |

Go/no-go: joints at the current cap under 5% of the time, peak speed under about 0.7 of no-load.
