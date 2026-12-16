# Handoff: Pet Robot (Pet Bot, the moving talking robot)

Snapshot: 2026-12-16. "Untested" means nobody has run it on real hardware.

## Goal
A tabletop robot that recognises specific people by face and voice, moves without falling off, and chats through a local or cloud LLM using the Garage@EEE Quiz Bank, running on a Raspberry Pi 8 GB.

## Planned stack
- Pi: OpenCV (YuNet/SFace), Vosk or whisper.cpp, Piper, a small LLM (1 to 3 B; Mistral 7B is likely too heavy).
- Hardware: ReSpeaker USB 4-mic array, camera, 5-inch screen, four encoder motors.
- Role folders: [`talking-robot/`](../../talking-robot). Older hardware tables there may predate PCB v2.1.

## PCB v2.1 (KiCad 10, 100 x 100 mm)
ESP32-S3-DevKitC-1 (N8R8), TCA9548A I2C mux, 2x TB6612FNG, MCP23017 (0x20) for 8 IR ports, 4 ultrasonic ports, AP63205 5 V / 2 A buck, AP2112K-3.3 for sensor 3V3, JST XH connectors. The Raspberry Pi is not fed by the onboard buck. The second barrel jack (J2) passes the 12 V input straight through to a separate step-down board that makes 5.1 V 5 A for the Pi. **Never plug the Pi into J2 directly.**

**The KiCad files are not on GitHub.** They are on the lead's laptop.

### Pin map

| Motor | Conn | IN1 | IN2 | PWM | ENC_A | ENC_B |
|---|---|---|---|---|---|---|
| M1 | J3 | 4 | 5 | 6 | 1 | 2 |
| M2 | J4 | 7 | 8 | 9 | 18 | 21 |
| M3 | J5 | 10 | 11 | 12 | 15 | 16 |
| M4 | J6 | 13 | 14 | 17 | 38 | 39 |

- `MOTOR_STBY` = GPIO48 (HIGH enables), shared by both drivers.
- J3 to J6 (6-pin): 1 motor out 1, 2 motor out 2, 3 3V3, 4 GND, 5 ENC_A, 6 ENC_B.
- Ultrasonic TRIG/ECHO (10k/20k dividers): USS1 40/41, USS2 42/46, USS3 3/45, USS4 47/44.
- SDA is GPIO43. IR1 to IR8 are MCP23017 GPA0 to GPA7.

### Board state (16 December)

| File in `PetRobot_v2.1\` | What it is |
|---|---|
| `PetRobot.kicad_pcb` | Re-placed layout with **no tracks** |
| `PetRobot_routed.kicad_pcb` | Routed copy with GND pours: 1 unrouted, 24 DRC errors |
| `PetRobot_routed_thermal.kicad_pcb` | Same with GND thermal reliefs: 9 starved-thermal errors, 2 missing GND links |
| `PetRobot_routed_fixed.kicad_pcb` | **Latest.** No clearance, short, unconnected or thermal errors; 19 placement errors (17 courtyard, 2 U2 keepout). Tracks not checked by eye |
| `PetRobot-backups\` | Only remaining copy of the routed 25 November board |

**Do not order any of these.** Start from `PetRobot_routed_fixed`, after checking whether anything was edited in KiCad since it was written (16 December).

Reviews and variants: [reference/pet-bot-pcb-v2-1-review.md](reference/pet-bot-pcb-v2-1-review.md), [reference/pet-bot-pcb-variants.md](reference/pet-bot-pcb-variants.md)

### To fix
1. Schematic: `motor_sw1` pin 2 is on a local `/VMOTOR` label. Change it to the global `VMOTOR` **before** Update PCB from Schematic, or the motor switch is cut off.
2. Buck and U7 stage parts sit under the ESP32 module (courtyard overlaps). Decide whether to move parts and re-route.
3. Clear the U2 keepout hits and GND pour islands, then re-run DRC by hand.
4. Move a 100 nF capacitor next to MCP23017 pins 9 and 10.
5. No reverse-polarity protection; check USB against jack 5 V back-feed.
6. Widen the 12 V path from J1 to J2 to about 1.5 mm or use a pour: the Pi branch alone draws about 2.4 A at 12 V.
7. Regenerate the JLCPCB BOM and CPL (they still list pin headers and the old J1).

## Firmware
[`firmware/PetBot_motor_encoder_test`](firmware/PetBot_motor_encoder_test/PetBot_motor_encoder_test.ino) is a motor and encoder bring-up sketch. **Never run on hardware.** `ENC_CPR` is a placeholder. Put the robot on a stand first: the self-test spins every motor.

The voice pipeline is shared with Desk Buddy: see the [Desk Buddy handoff](../desk-buddy/README.md#voice-chatbot-planned-untested).

## Still to design
Pi to ESP32 protocol (USB serial is a candidate, with a motor-stop timeout), edge and obstacle stop that works without the Pi, chassis, load benchmark on the Pi.

## Decisions waiting (proposals, not agreed)

| Question | Proposal |
|---|---|
| Purpose and location | Garage@EEE greeter; confirm where |
| Definition of done | Recognise 3 enrolled people, stay on a table 10 min, answer 10 Quiz Bank questions |
| Cloud or on-Pi | Face, voice ID and wake word on the Pi; speech and LLM in cloud with offline fallback |
| Who is recognised | Opt-in committee members; data kept on the Pi; delete on request |

## Next tasks to hand out

| Task | Who | They learn |
|---|---|---|
| VMOTOR label fix, layout clean-up, DRC | PCB member | Schematic-board sync, DRC |
| Motor and encoder test on a stand (needs an assembled board) | Microcontroller member | Encoder bring-up |
| LLM size benchmark on a Pi 8 GB | Software member | Profiling memory and speed |
