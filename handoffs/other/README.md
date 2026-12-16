# Handoff: other builds and Enhancements work

Builds outside [Pet Robot](../pet-robot/README.md), [More Tea](../more-tea/README.md) and [Desk Buddy](../desk-buddy/README.md).

Snapshot: 2026-12-16.

## Enhancements role
Main committee for Enhancements under Operations: handles laser cutter and 3D printer requests and assigns tinkering projects.

## Builds with work on record

| Build | State |
|---|---|
| Laser-cut plate, 200 x 150 mm (`Sketch5`) | Reviewed 10 December; latest version is v17. Material and thickness unconfirmed; export `.rld` from RDWorks. Engrave a scrap piece first |
| Microduck on STS3215 (7.4 V) | Design package only: 15 servos need a robot about 1.5x larger (about 37.5 cm, 2.1 kg). Servo speed is the main risk. No gait trained, nothing printed. Mesh licence is CC BY-NC-SA 4.0. [Details](reference/microduck-sts3215.md) |
| HC-SR04 sensor holder | STL and Python source made, not test printed |
| ArUco tiles (IDs 0 to 5, 40 mm) | 3MF made, not opened in Bambu Studio |
| Fin Ray gripper finger | Iterated to v17; print and pull-test |
| UV colour-change printing | Idea only |

## Named builds with no record yet
Smart filament locker, mechanical flip clock, X1C screen locker, doorbell automation, CoreXY Ender conversion, wireless bike light (manufacturers to be sourced from Ningbo), MoreRobot SO-101 (Ubuntu 22.04, ROS 2 Humble, MoveIt2, Gazebo and Isaac Sim).

Start each of these by writing its goal, owner, parts and first test.

## Repos not yet tied to a build
- [esp32_eyes](https://github.com/Aqid2108/esp32_eyes): two animated OLED eyes on an ESP32 with IMU reactions.
- [MoreNeck](https://github.com/Aqid2108/MoreNeck): Windows port of a 3-servo head and neck project (original by Simon Tan).

## Gotchas worth keeping
- Jetson with very weak Wi-Fi: check the antennas are fitted.
- SSH drops: turn off Wi-Fi power saving, lock to one access point, use `tmux`.
- WS2812B on a Pi 5: `rpi_ws281x` does not work; use a separate 5 V supply above 16 LEDs.
- STS3215 torque: keep continuous joint load under one third of stall.
