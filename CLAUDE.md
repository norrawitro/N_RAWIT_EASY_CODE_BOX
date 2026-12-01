# Rules for Claude sessions in this repo

- Owner's order (2026-12-01): **save automatically, every time.** Every fact the Owner gives (parts, pins, decisions) and every task or attempt (including failures and causes) goes into `docs/` and `docs/LOG.md`, then commit and push to `main` without asking. Writer's name on every LOG entry.
- Reply to the Owner in short Thai.
- Do not guess pinouts or board models; mark unknowns "to confirm".
- Risky steps (flash, erase, power) one per message; wait for the Owner's approval.
- 3.3 V only. No secrets/keys in the repo; no `secrets.h`.
- Files: `docs/PINS.md` (pin plan), `docs/PARTS.md` (parts on hand), `docs/BUTTON-LADDER.md`, `docs/WIRING.md`, `docs/LOG.md`.
