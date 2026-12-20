# Programmable Bench Power Supply (ESP32-C3 Super Mini)

Status: **Prototype / Unverified Fine-Tune Values on Bench**

Compact 0-24V variable bench power supply built around an XL4016 buck stage, an ESP32-C3 Super Mini controller powered from an isolated 3.3V rail, INA219 current/bus sensing,
dual HW-069 v1.2.1 displays, coarse/fine voltage and current trimmers, and output protection.

## Key Features
- **Buck Stage:** XL4016 step-down converter targeting 0-24V output.
- **Isolated Control Rail:** Dedicated isolated 3.3V supply for ESP32-C3 Super Mini, sensing, and display logic to reduce ground noise.
- **Measurement & Readouts:** INA219 current/voltage monitoring paired with dual HW-069 v1.2.1 displays.
- **Protection Stage:** Dual low-side MOSFET overcurrent/short-circuit cutoff, manual reset switch, and high-side P-Channel MOSFET output protection.
- **Stage 2 AC Feed:** 12V center-tapped (3-wire) transformer with rectifier/filter stage (verify diode types, filter caps, and ground reference star point).
- **Coarse & Fine Tuning:** Lower-value pot for coarse adjustment and higher-value pot for fine adjustment:
  - Voltage fine-tune (drafted): 100kΩ pot with two 33kΩ end-stop resistors in parallel with the XL4016 voltage pot.
  - Current control & fine-tune (drafted): 10kΩ coarse pot + 1kΩ fine pot with two 330Ω end-stop resistors (or optional 10kΩ/100kΩ standardization pending bench check).

## Repository Layout
- `README.md` — Project overview and current status
- `hardware/wiring.md` — Pin mapping, power domains, and protection notes
- `hardware/BOM.md` — Bill of materials
- `firmware/bench_psu_c3/` — Arduino sketch / skeleton (Arduino IDE 1.8.19)
- `calibration/notes.md` — Pending physical verification and trim delta logs
- `docs/stage2-notes.md` — Transformer, rectifier, and P-Channel gate notes

## Pending Verification
- Confirm exact resistor/potentiometer values on the physical PSU once back on the bench.
- Verify `analogRead` pin compatibility, gate clamp headroom, and common ground/reference points before connecting external loads.
- Keep secrets, local IPs, and personal test logs out of tracked files.
