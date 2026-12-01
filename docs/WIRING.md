# NRB Easy Code Box: wiring table (PROPOSAL)

> NOTE (Manager cloud, 2026-12-01): the button ladder sections below (parallel ladder) are the Manager's first proposal. The NRB session proposed a series-string ladder that also reads several buttons at once: see `docs/BUTTON-LADDER.md`, used by `tests/button_test/button_test.ino`. If the Owner approves it, that file replaces the button sections here. Mic and buzzer: follow the newer text in this file (NRB session).

Written by Manager cloud, 2026-12-01, for the Owner. No earlier IO plan was found in the notebooks or repos, so this is a proposal. Check it before wiring. Board: ESP32-C3 (exact board and its on-board OLED pins not confirmed).

## Pins to avoid on ESP32-C3
- GPIO2, GPIO8, GPIO9: strapping pins (boot mode). GPIO18/19: USB. GPIO20/21: serial debug. GPIO11-17: flash, not usable.
- Free for our use: GPIO0, 1, 3, 4, 5, 6, 7, 10.

## Table
| Part | Part pin | ESP32-C3 | Note |
|---|---|---|---|
| Microphone (I2S, INMP441 type) | VDD | 3V3 | 3.3 V only |
| | GND | GND | |
| | SCK (bit clock) | GPIO4 | |
| | WS (word select) | GPIO3 | |
| | SD (data out) | GPIO7 | mic to ESP, input only |
| | L/R | GND | GND = left channel |
| Buzzer (passive) | + | GPIO10 via 100 ohm | PWM tone. Active buzzer: same wiring, on/off only |
| | - | GND | A speaker or a large buzzer: use NPN (2N2222/S8050) + 1 kohm base resistor, diode across a coil |
| OLED | SDA / SCL | on-board pins (to confirm) | code in `N_RAWIT_EASY_CODE_BOX` uses SDA8/SCL9; notebooks list SDA5/SCL6 for the C3 OLED board. Do not rewire until confirmed |
| Buttons 1-4 (ladder A) | common node | GPIO0 (ADC1_CH0) | 10 kohm from 3V3 to node (external pull-up) |
| Buttons 5-8 (ladder B) | common node | GPIO1 (ADC1_CH1) | 10 kohm from 3V3 to node (external pull-up) |

## Button ladders
Each button connects the node to GND through its own resistor. Calculated with ideal 12-bit counts (3.3 V = 4095). Thresholds in the existing code: none > 3800, 3000, 2200, 1400, 600.

| Position | Resistor to GND | Expected counts | Code range | Name in existing code (ladder A / ladder B) |
|---|---|---|---|---|
| none pressed | - | 4095 | > 3800 | - |
| 1 | 47 kohm | about 3380 | 3000-3800 | L / R |
| 2 | 18 kohm | about 2640 | 2200-3000 | UP / SELECT |
| 3 | 8.2 kohm | about 1850 | 1400-2200 | DOWN / CANCEL |
| 4 | 3.3 kohm | about 1015 | 600-1400 | LEFT / PLAY |

Optional extra on ladder A only (existing code also reads them): 1.2 kohm = RIGHT (100-600), 0 ohm = PAUSE (below 100). Not needed for 8 buttons.

## Checks before power
1. All parts 3.3 V. Never 5 V on the mic or any GPIO.
2. Power off while wiring. GND first.
3. Real ADC counts differ from the ideal ones (ESP32-C3 ADC is nonlinear near the top): read each button with the serial monitor and adjust thresholds if two ranges overlap. Set ADC attenuation to 11 dB.
4. Names of the 8 buttons are only the names in the existing code; rename as the Owner wants.
5. The existing code (EASY CODE OS v0.1) has no microphone or buzzer driver yet: that code must be written after wiring.

## Ladder with the Owner's resistors (1k, 3.3k, 5.1k, 10k) - USE THIS ONE
Decided 2026-12-01 (Manager cloud): the Owner has only 1k, 3.3k, 5.1k, 10k, so the 47k/18k/8.2k/3.3k table above is replaced. Same circuit: 10 kohm from 3V3 to the node (pull-up); each button connects the node to GND through its own resistor. Two ladders: A on GPIO0, B on GPIO1.

| Position | Resistor to GND | Expected counts | New code range |
|---|---|---|---|
| none pressed | - | 4095 | > 3000 |
| 1 | 10 kohm | about 2050 | 1700-3000 |
| 2 | 5.1 kohm | about 1385 | 1200-1700 |
| 3 | 3.3 kohm | about 1015 | 700-1200 |
| 4 | 1 kohm | about 370 | below 700 |

Parts for 8 buttons: 4 x 10k (2 pull-ups + 2 for button 1), 2 x 5.1k, 2 x 3.3k, 2 x 1k.
The thresholds in EASY CODE OS v0.1 (3000/2200/1400/600) do NOT match these values: change them to the ranges above. Gaps are smaller than before (about 370 counts between 1385 and 1015): read real counts on the serial monitor and adjust. Optional 100 nF capacitor from each node to GND against noise.

## Buzzer and mic wiring (Claude, NRB session, 2026-12-01) - USE THIS ONE
### Buzzer (passive, no built-in driver)
Option A, direct (quiet, safe for GPIO): about 14 mA.
```
GPIO10 --[220]-- (+) BUZZER (-) -- GND
```
Option B, NPN driver (louder; needed for a magnetic buzzer or speaker).
```
3V3 ----+---------+
        |         |
     BUZZER     diode 1N4148 (stripe to 3V3)
        |         |
        +---------+
        |
        C
GPIO10 --[1k]-- B   NPN (S8050 / 2N2222)
        E
        |
       GND
```
**Owner confirmed (2026-12-01): magnetic buzzer (coil + magnet) -> use Option B (NPN + diode).** Option A is not used: a coil gives voltage spikes back to the GPIO and is quiet.
Owner has no 2N2222. Any small NPN works: S8050, S9013, S9014, BC547, BC337, 2N3904 (or logic-level N-MOSFET AO3400). To confirm what is on hand.
Temporary option if no transistor: direct drive with a diode across the buzzer (protects the GPIO), quiet.
```
GPIO10 --[220]--+-- (+) BUZZER (-) --+-- GND
                |                    |
                +--|<|-- 1N4148 -----+   (stripe to the GPIO side)
```

### Microphone (INMP441 type, model to confirm)
```
INMP441      ESP32-C3
VDD  ------- 3V3   (never 5V)
GND  ------- GND
SCK  ------- GPIO4
WS   ------- GPIO3
SD   ------- GPIO7
L/R  ------- GND   (left channel)
```
Keep mic wires short (< 10 cm).

### Buzzer decision (Owner has no transistor and no diode, 2026-12-01; Claude, NRB session)
Use direct drive for now:
```
GPIO10 --[220]-- (+) BUZZER (-) -- GND
```
- Current about 3.3 V / (220 + coil) = about 13 mA (GPIO limit 40 mA, keep under 20 mA).
- Coil spike: 220 ohm limits it; the chip's internal ESD diodes take the small rest. Small risk, accepted for testing only.
- Quiet. Later buy S8050 + 1N4148 (cheap) and switch to Option B.
- To confirm: coil resistance (multimeter across the buzzer).
