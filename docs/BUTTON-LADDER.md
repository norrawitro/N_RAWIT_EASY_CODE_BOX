# Button ladder that also reads several buttons at once (PROPOSAL)

Written by Claude (NRB session), 2026-12-01. Replaces the parallel ladder in `docs/WIRING.md` if the Owner approves.
Goal: per ADC pin, 4 buttons -> 16 states, so the code knows which buttons are pressed, including any combination.

## Why the old ladder cannot do it
Parallel ladder (each button + resistor to GND): pressing two buttons puts the resistors in parallel and gives a value equal to another single button (e.g. 10k||5.1k = 3.38k, almost the 3.3k button).

## New circuit: series string, each button shorts its own resistor
```
3V3 --[3.3k]--+-- GPIO0 (ladder A) / GPIO1 (ladder B)
              |
            [270]  <- button 1 across this resistor
              |
            [510]  <- button 2 across
              |
            [1k ]  <- button 3 across
              |
            [2k ]  <- button 4 across
              |
             GND
```
### Full schematic, both sides (Claude, 2026-12-01)
```
        LEFT side (GPIO0)                      RIGHT side (GPIO1)

 3V3 ──[ 3.3k ]──●──────► GPIO0         3V3 ──[ 3.3k ]──●──────► GPIO1
                 │                                       │
           A1 ●──┴──┐                              B1 ●──┴──┐
              │     │                                 │     │
            [270] [SW L1]                           [270] [SW R1]
              │     │                                 │     │
           A2 ●──┬──┘                              B2 ●──┬──┘
                 │                                       │
           A2 ●──┴──┐                              B2 ●──┴──┐
              │     │                                 │     │
            [510] [SW L2]                           [510] [SW R2]
              │     │                                 │     │
           A3 ●──┬──┘                              B3 ●──┬──┘
                 │                                       │
           A3 ●──┴──┐                              B3 ●──┴──┐
              │     │                                 │     │
            [ 1k] [SW L3]                           [ 1k] [SW R3]
              │     │                                 │     │
           A4 ●──┬──┘                              B4 ●──┬──┘
                 │                                       │
           A4 ●──┴──┐                              B4 ●──┴──┐
              │     │                                 │     │
            [ 2k] [SW L4]                           [ 2k] [SW R4]
              │     │                                 │     │
           A5 ●──┬──┘                              B5 ●──┬──┘
                 │                                       │
 GND ────────────●                      GND ─────────────●
```
Nodes with the same name are the same point (A1 = GPIO0 node, A5 = GND).
Each switch is connected across (in parallel with) its own resistor: pressing it shorts that resistor.

### Tactile button with 4 legs (6x6 mm)
```
   leg1 ●────● leg2      leg1-leg2 always connected
        │ SW │           leg3-leg4 always connected
   leg3 ●────● leg4      pressed: 1/2 connect to 3/4
```
Use two **diagonal** legs (leg1 + leg4): they are always on different sides, so the wiring is right whichever way the button is turned.

Each button's two legs go to the two ends of its resistor. Pressing it shorts that resistor. Values are close to binary (1:2:4:8), so every combination gives a different total.
Found by a search over all the Owner's resistors (best minimum gap, all states below 2500 mV, the ESP32-C3 ADC range at 11 dB).

## The 16 states (ideal values)
| mV | R string | Pressed |
|---|---|---|
| 1762 | 3780 | none |
| 1701 | 3510 | 1 |
| 1642 | 3270 | 2 |
| 1571 | 3000 | 1+2 |
| 1509 | 2780 | 3 |
| 1426 | 2510 | 1+3 |
| 1345 | 2270 | 2+3 |
| 1245 | 2000 | 1+2+3 |
| 1156 | 1780 | 4 |
| 1036 | 1510 | 1+4 |
| 917 | 1270 | 2+4 |
| 767 | 1000 | 1+2+4 |
| 631 | 780 | 3+4 |
| 442 | 510 | 1+3+4 |
| 250 | 270 | 2+3+4 |
| 0 | 0 | all 4 |

Smallest gap: about 59 mV (top of the range).

## Limits and how the code handles them
- With 5% resistors, worst case the states can overlap. Fix in code: **calibrate once** (read "none" and each single button, compute the real resistor values, rebuild the 16-entry table, save to NVS). After that only noise matters.
- Read with `analogReadMilliVolts()`, average 32 samples, attenuation 11 dB.
- Pick the nearest state; if the nearest is farther than half a gap -> result 0 (invalid, ignore), and require 3 equal reads in a row (debounce).
- Output: a 4-bit mask per ladder (bit0 = button 1 ... bit3 = button 4), 8 bits for both ladders.

## Parts for 8 buttons
2 x 3.3k, 2 x 270, 2 x 510, 2 x 1k, 2 x 2k. Optional 100 nF from each GPIO node to GND.

## Not confirmed yet
- That GPIO0 and GPIO1 are on the board's header (board model unknown).
- Real ADC noise on this board: test before trusting 16 states.
