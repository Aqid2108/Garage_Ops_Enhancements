# More Tea: H30 IMU and Yahboom motor board bring-up

Bench work on 6 and 7 December 2026, from a Windows laptop.

## H30 IMU (working)
- 460800 baud, 8N1, streams without a command, about 202 Hz, 0 checksum errors in a 303-frame capture.
- Frame: `59 53`, 2-byte counter, 1-byte length (60), payload, 2-byte running-sum checksum over counter, length and payload. 67 bytes.
- Items (id, len, int32 little-endian, scale 1e-6): `0x10` accel (m/s2), `0x20` gyro (deg/s), `0x40` Euler (pitch, roll, yaw), `0x41` quaternion.
- Set the ROS 2 Yesense/Wheeltec driver to 460800. Mount Z up or set the frame transform.

## Yahboom 4-channel encoder motor board (CH340K)
- 115200 8N1, commands `$...#` ([command reference](https://github.com/YahboomTechnology/4-Channel-Motor-Drive-Module/tree/master/1.Introduction)). Firmware 1.7.3.
- `$read_vol#` battery, `$read_flash#` settings, `$upload:1,0,0#` / `$upload:0,0,0#` encoder stream on/off (reply `$MAll:M1,M2,M3,M4#`), `$pwm:m1,m2,m3,m4#`.
- `$pwm` adds a 1600 (of 3600) dead zone, so small values are already about 45% duty.
- Saved settings: motor type 2, 11 encoder lines, reduction 45, wheel 67 mm, PID 0.8/0.06/0.5. The fitted motor is 1:56, so check these.

## Safety
- Lift the wheels, send stop (`$pwm:0,0,0,0#`) several times, keep a hand on the power.
- A [third-party report](https://github.com/Awahara/XJTLU-RBE201TC) says the board can stop accepting commands after upload is enabled (not seen on 1.7.3).
- Bad motor or encoder wiring dropped the USB link and once reset the board. Inspect a cable before driving a port that did this.

## State at the end of the session

| Motor | Turns | Encoder counts under power |
|---|---|---|
| M1 | yes | **no** (counts when turned by hand) |
| M2 | yes | yes, about 6,600/s at full power |
| M3 | yes | yes, about 6,600/s |
| M4 | yes | yes, about 6,600/s |

Encoder faults moved between motors with handling, so secure every encoder plug.

## Next (not done)
- Put M4's working encoder cable on M1 to separate cable from motor.
- Check whether M1 is the same motor model (11 PPR encoder).
- Invert direction in firmware so all wheels count the same way for positive PWM.
