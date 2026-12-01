# PINS: ESP32-C3 OLED board (0.42" 72x40)

Written by Claude (NRB session), 2026-12-01.

## Header pins (Owner, 2026-12-01)
GPIO0, GPIO1, GPIO2, TX, RX, 3V3, GND, 5V, GPIO3, GPIO4, GPIO5, GPIO6, GPIO7, GPIO8, GPIO9, GPIO10.

## Facts from the ESP32-C3 chip datasheet (not board-specific)
- ADC1 (usable analog): GPIO0, 1, 2, 3, 4. GPIO5 is ADC2: do not use for analog (ADC2 is unreliable on C3).
- Strapping (boot mode): GPIO2, GPIO8, GPIO9. GPIO9 low at reset = download mode. Avoid pulling them the wrong way at boot.
- TX/RX = UART0 (GPIO21 / GPIO20 on the chip). The USB port uses GPIO18/19 (not on the header).

## Pin plan
| GPIO | Use | Status |
|---|---|---|
| 0 | Buttons LEFT (4, ADC ladder) | planned |
| 1 | Buttons RIGHT (4, ADC ladder) | planned |
| 2 | - | free (strapping, ADC1; keep free or input that is HIGH at boot) |
| 3 | Mic WS | planned |
| 4 | Mic SCK | planned |
| 5 | OLED SDA | **CONFIRMED 2026-12-01** by Serial "OLED: found SDA=5 SCL=6" (Vivobook i7 session). Old note: **likely** (old record: `common-display/firmware/NrwOS/boards/c3oled.h`: SDA5/SCL6, I2C 0x3C, from the Arduino_GFX example ESP32_C3_OLED_7240; that port was compiled only, never flashed, so NOT verified on the board) |
| 6 | OLED SCL | **CONFIRMED 2026-12-01** (same Serial line). Old note: **likely** (same source; confirm with the probe in `tests/button_test`) |
| 7 | Mic SD | planned |
| 8 | OLED SDA? (old code) / strapping | **to confirm** (old code: SDA8/SCL9) |
| 9 | OLED SCL? (old code) / strapping, maybe BOOT button | **to confirm** |
| 10 | Buzzer (passive, PWM, 100 ohm) | planned |
| TX (21) | serial debug | keep free |
| RX (20) | serial debug | keep free |

## Free pins
- Sure: GPIO2 (with care), TX, RX.
- Plus GPIO8/9 if the OLED is on 5/6, or GPIO5/6 if the OLED is on 8/9.
- How to confirm the OLED pins without guessing: an I2C scan sketch that tries 5/6 and 8/9 and prints which pair finds address 0x3C. Read-only, no wiring needed.

## Owner's plan
2 analog pins: LEFT side 4 buttons, RIGHT side 4 buttons. GPIO0 + GPIO1 fit this (both ADC1). See `docs/BUTTON-LADDER.md`.

## Old record found 2026-12-01 (Manager cloud)
- `common-display` `c3oled.h` (board `c3oled`, ESP32-C3 4MB): OLED SSD1306 0.42" 72x40, I2C SDA 5 / SCL 6, address 0x3C; only button = BOOT on GPIO9 (`INPUT_PULLUP`). Pins taken from the Arduino_GFX example ESP32_C3_OLED_7240. Notebook note (2026-11-14, RPi session): the Owner's "0.47" OLED" is probably this 0.42" SSD1306 (to confirm).
- The old EASY CODE OS code (SDA8/SCL9) was written for another board/wiring; do not trust it for this board.
- GPIO9 is the BOOT button here, so do not use it for the buttons or mic.
