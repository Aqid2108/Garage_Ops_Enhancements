# Handoff: Desk Buddy (stationary robot and voice)

Snapshot: 2026-12-16. "Untested" means nobody has run it on real hardware.

## Lamp
A 5-joint desk lamp robot (`base_yaw`, `shoulder`, `elbow`, `wrist`, `head_yaw`). The older one-servo "Desk Buddy V1.0" guide describes a different build.

- **Simulator:** [desk-buddy-sim](https://github.com/Aqid2108/desk-buddy-sim). 15 emotions and gestures, JSON motion scripts, recording to video and CSV. Its README has Windows steps.
- Tested on Linux only. **Not tried on Windows or on the real lamp**, and nothing drives the servos from the recordings yet.
- CAD (assembled and exploded STEP) and the original MuJoCo folder are on the lead's laptop.

## Team goals
Emotions through movement; laptop face recognition changing an RGB LED through an ESP32; ESP32 control with a Raspberry Pi link; a camera holder as the head. Check the camera head against the lamp CAD.

## Voice chatbot (planned, untested)
This pipeline is shared with [Pet Robot](../pet-robot/README.md). A visitor speaks to a Pi; Whisper transcribes; a model on a lab desktop answers over Tailscale from the Quiz Bank; Piper speaks the reply. No gate of the setup checklist has been passed. The two scripts (`pi_client.py`, `build_system_prompt.py`) are **not on GitHub**.

## Open items
- Servo part: the model assumes STS3215, but the assembly names an SCS215. Confirm before buying or driving.
- Compatibility with [lampOS](https://github.com/autonomous-ai/lampOS): joint names, ranges, fifth joint and recording format differ, so recordings need conversion and a sign and zero check.
- Run lampOS's centre-of-gravity check on recordings before playing them on hardware.
- Model fit on the desktop GPU is unproven.
- Decide what visitor speech is kept and tell visitors.

## Next tasks to hand out

| Task | Who | They learn |
|---|---|---|
| Follow the simulator README on Windows | Any member | Python environments |
| Confirm the servo model | Mechanical member | Reading datasheets and part labels |
| Script sending a recording to real servos, one joint first | Software member | Servo bus and safety limits |
