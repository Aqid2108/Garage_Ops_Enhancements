# PCB 1 (power distribution): review of the repo files, 15 December 2026

Reviewed [`navigator_robot_pdu`](https://github.com/riley-trinhhaiduong/navigator_robot_pdu) at commit `8a44f70` (10 Dec): KiCad ERC and DRC, pin-by-pin schematic against board. Read-only; nothing tested on hardware. Re-check against the latest commit before acting.

**The board is a placement draft that no longer matches the schematic:** 0 tracks, no outline, 156 unrouted, parts missing, and 13 parts with no nets. Do not route or order.

## Schematic, must fix
1. **Q103 is not in the power path.** F102's output and Q103's drain are both `+24VF`; the source net `Net-(D103-K)` feeds nothing, so reverse battery only trips D111 and the fuse. Name the F102 pin 2 to Q103 pin 2 wire `+24V_FUSE`, join Q103 pin 3 to `+24VF`, delete D103. Then highlight that net and check it reaches U103 pin 2, Q102 pin 5 and R116.
2. **R102 (47 ohm) from that net to GND** would take 0.54 A and 13.5 W in a 0603. Delete it.
3. **Stray D119** at about x = 4376, y = -1623 mm, unconnected. Delete it.
4. **`PWR-EN_1` / `PWR-EN_2`** are hierarchical labels on the root sheet (4 ERC errors). Use local labels.

## Board, must fix
5. Missing from the board: C117, C118, C119, D118, D119, Q103, R125. Left over: D101, Q101. R117/R118 are swapped (as placed, over-voltage trip would be about 218 V, not 28 V). C104, C111, R102, R109 and TP112 values differ. `PWR-EN` is one net, so the e-stop is bypassed. After the schematic fixes, Update PCB from Schematic with "replace footprints" for C104 and R109.
6. **Pad names do not match pin numbers:** F102, F104, F107, F109 (pads 1A/1B/2A/2B); J102, J103, J105, J106, J108, J114 to J117 (pads +/-). Rename to 1 and 2 in the library (check XT30 polarity silk) and confirm all 13 get nets.
7. No Edge.Cuts outline; nothing routed.
8. C117/C118 (0.1 uF) use an 8 mm radial footprint; use 0805, 16 V or more.

## Should fix
- R125 to 10 k (5.1 k dissipates over its 0603 rating).
- U103 (MSOP-10) pad gap is 0.15 mm: 8 clearance errors, and it does not meet 2 oz copper limits. Decide 1 oz with wide pours, or ask the fab.
- Set net classes and via size for the chosen copper weight (24 V, 12 V, 5 V, signal).
- J101/J104 push-in terminals are rated 10 to 17.5 A depending on source; the brief asked for screw, 15 A or more.
- J109 to J111 stock barrel jacks are typically 5 A; arm ports need 7 A or more.
- Commit a project symbol and footprint library (`${KIPRJMOD}`), so teammates can edit footprints.
- On first placement check Q103's footprint: pad 1 gate, tab drain, pad 3 source.
- C115 10 nF to 33 nF and scope the inrush; add 100 uF on 5 V; five 5 V fused outputs total 6.75 A against a 3 A buck; add PWR_FLAGs.

## Checked and fine
LM5060 divider (about 18 V under-voltage, 28 V over-voltage), e-stop fail-safe in the schematic, R120 VDS trip (about 36 A at 4 mohm), Q103 gate network topology, TPS54302 feedback (about 5.08 V), TVS orientation, USB charge-only wiring, indicator LED currents.

## Not checked
Routing, current widths, thermals, TVS footprints against datasheets, any hardware.

## Split for members
- Schematic clean-up (1 to 4, R125): net labels and reading ERC.
- Footprints and library (6, 8, library): pad number against pin number.
- Board sync, outline, net classes (5, 7), after the two above.
