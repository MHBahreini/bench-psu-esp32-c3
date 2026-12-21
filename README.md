# DIY Variable Bench Power Supply (ESP32-C3 SuperMini)

Version: **v1.2** (2026-12) — Status: **Code-Aligned Draft (Pending Final Bench Verification)**

A modular DC bench power supply built around an **ESP32-C3 SuperMini**, **INA219** high-side voltage/current monitor, dual **HW-069 (TM1637)** 4-digit 7-segment displays, **XL4016** buck stage, dual-MOSFET electronic cutoff, and front-panel **Coarse/Fine** analog controls.

## Operating Specs
- **Output Voltage:** 0–24V DC (Coarse + Fine potentiometers with series resistor scaling on the `XL4016` stage)
- **Adjustable Current Limit:** 20 mA – 3000 mA (3.00 A) via Coarse + Fine potentiometers with series resistor scaling + `100nF` filtering on `GPIO4` (`ADC1`)
- **Display Resolution:** Dual HW-069 displays (`0.01V` scaling up to `100V`; full 4-digit integer `mA` readout and temporary `3000 ms` limit preview on knob change)
- **Protection & Recovery:** Fast overcurrent trip (`Err` on current display, output forced `LOW` via `GPIO10`), momentary reset switch (`GPIO2`, active `LOW`), and P-MOSFET reverse-polarity protection (`IRF9540` / `4905` + `10kΩ` + `12V` Zener)

## Power & Control Architecture
- **AC Front-End:** `~28V AC` step-down transformer → bridge rectifier → bulk electrolytic filter capacitor(s) → `XL4016` buck converter
- **Logic & Isolation:** Dedicated isolated/regulated `3.3V` rail for the `ESP32-C3 SuperMini` and `ADC1` reference stability
- **Front-Panel Controls (4 Pots + Series Resistors):**
  - Voltage **Coarse** & **Fine** potentiometers with series resistor(s)
  - Current-limit **Coarse** & **Fine** potentiometers with series resistor(s) feeding `GPIO4`

## Repository Structure
- `hardware/BOM.md` — Bill of materials including AC front-end, filtering, and 4-potentiometer controls
- `hardware/wiring.md` — Pinout, power tree, protection notes, and front-panel control wiring
- `docs/v1.2-notes.md` — Firmware behavior, averaging/EMA details, and bench checklist
- `docs/fine-tuning.md` — Calibration, deadband tuning, and short-circuit verification
- `firmware/bench_psu_c3/bench_psu_c3.ino` — Arduino IDE sketch (`v1.2`)
- `.gitignore` — Build, OS, and local artifact exclusions

## Bench Verification Checklist
1. Confirm `INA219` shunt value and tune `CURRENT_CAL_FACTOR` against a reference meter.
2. Verify `GPIO4` ADC swing under `ADC_11db` and tune `POT_DEADBAND_MA` / series resistor values for smooth Coarse/Fine feel.
3. Confirm `GPIO10` MOSFET module logic polarity and trip/reset behavior (`GPIO2`) under controlled load and short tests.
4. Measure transformer, rectifier, filter-cap, and `XL4016` temperature rise under sustained load.
