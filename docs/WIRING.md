# NRB Easy Code Box: wiring table (PROPOSAL)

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
