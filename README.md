# DIY Variable Bench Power Supply (ESP32-C3 SuperMini)

Version: **v1.2** (2026-12) — Status: **Code-Aligned Draft (Pending Final Bench Verification)**

Variable DC bench power supply built around an **ESP32-C3 SuperMini**, **INA219** voltage/current monitor, dual **HW-069 (TM1637)** 4-digit displays, **XL4016** buck stage, and electronic overcurrent cutoff via a dual MOSFET module.

## Operating Specs
- **Output Voltage:** 0–24V DC
- **Adjustable Current Limit:** 20 mA – 3000 mA (3.00 A) via 10kΩ potentiometer + 100nF filtering
- **Protection:** Fast overcurrent trip (`Err` on current display, output cut via `GPIO10`), momentary reset button (`GPIO2`), and P-MOSFET reverse-polarity protection

## Repository Structure
- `hardware/BOM.md` — Bill of materials (v1.2)
- `hardware/wiring.md` — Pinout, power domains, and protection notes
- `docs/v1.2-notes.md` — Firmware behavior, filtering, and bench check items
- `firmware/bench_psu_c3/bench_psu_c3.ino` — Arduino IDE sketch (v1.2)
- `.gitignore` — Build & local artifact exclusions
