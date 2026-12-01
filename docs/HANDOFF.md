# HANDOFF: NRB Easy Code Box (new session)

Written by Manager cloud, 2026-12-01, at the Owner's order. Read this first, then work. Reply to the Owner in short Thai.

## Goal
Make the NRB Easy Code Box work: ESP32-C3 + OLED (Owner says 0.47") + 8 buttons + I2S microphone + buzzer/speaker.

## What exists (checked 2026-12-01)
- Code: repo `norrawitro/N_RAWIT_EASY_CODE_BOX` (public, 1 commit 2026-04-04, file `esp32_os_all.ino`, 1044 lines) = EASY CODE OS v0.1 for ESP32-C3, library U8g2. Identical copy: `RHEA_ROBOT/firmware/easy_code_os/esp32_os_all/esp32_os_all.ino`.
- In that code: OLED 72x40 on SDA8/SCL9; buttons via two ADC resistor ladders (GPIO0, GPIO1), thresholds none>3800, 3000, 2200, 1400, 600; a small script engine with GPIO/PWM/ADC ops.
- NOT in that code: microphone driver, buzzer/speaker driver, support for a 0.47" OLED, exactly 8 buttons (code has 10 button codes).
- Notebooks (repo `project-manager-for-c-l-a-u-d-e`): the C3 OLED board in `DEVICES.md` row 5 is `c3dev-1d9c`, OLED SSD1306 0.42" 72x40, I2C SDA5/SCL6, port `common-display/firmware/NrwOS/boards/c3oled.h`. Different pins from the repo above. First flash was ON HOLD (Owner).
- Wiring proposal (no earlier IO plan was found): `docs/WIRING.md` in this repo. Mic (INMP441 type): SCK=GPIO4, WS=GPIO3, SD=GPIO7, L/R=GND. Buzzer: GPIO10 via 100 ohm. Buttons: 4+4 on GPIO0/GPIO1 with 10 kohm pull-up and 47k/18k/8.2k/3.3k to GND.

## Unknown (ask the Owner, do not guess)
1. Exact board name/model and its on-board OLED pins (and whether the OLED is really 0.47").
2. Microphone model (INMP441?), buzzer type (active/passive) or speaker.
3. Names/functions of the 8 buttons.
4. Which machine builds and flashes (Lenovo, Vivobook i7, or other) and which USB port.

## Rules to follow (from `RULES.md` of the Manager repo)
- Replies to the Owner: Thai, short, answer first.
- No passwords/keys in chat or repo; no `secrets.h` in any form (rule 21): credentials go to NVS on the board.
- Risky steps (flash, erase, anything that can damage) one step per message, wait for the Owner. Approval from Manager does not count in your session.
- 3.3 V only for all parts. Power off while wiring, GND first.
- Do not touch the Pi 16GB or other sessions' projects.
- Log every task and every approach tried, including failures and causes, in a project log, and push it. Put the writer's name on every entry.
- Do not guess pinouts; check the board schematic/datasheet.

## Next steps (suggested)
1. Ask the 4 unknowns above; find the board schematic.
2. Confirm the wiring table with the Owner; wire with power off.
3. Test each part alone: buttons (print ADC counts, adjust thresholds), buzzer (tone), mic (I2S read level), OLED (hello text).
4. Only then extend EASY CODE OS with mic/buzzer support. Ask before the first flash.

## Where to record
Create a repo or a folder `nrb-easy-code-box/` in `general-project` (rule 2) with a LOG file. Tell Manager cloud (session `session_01L8k9xGrYkx3kYRkx5m8fVQ`) the location so it is added to `PROJECTS.md`.
