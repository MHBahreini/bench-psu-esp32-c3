# Bill of Materials (BOM)

Status: **Draft — Pending Physical Bench Verification**

| Qty | Part | Notes |
|---:|---|---|
| 1 | ESP32-C3 Super Mini | Main controller (isolated 3.3V rail) |
| 1 | XL4016 step-down module | 0-24V buck stage |
| 1 | INA219 current/voltage sensor module | Bus & current monitoring |
| 2 | HW-069 v1.2.1 display module | Voltage & current readouts |
| 1 | Isolated 3.3V power supply | Noise separation for logic, sensors & displays |
| 1 | Dual low-side MOSFET module | Overcurrent / short-circuit cutoff |
| 1 | Reset switch | Manual trip recovery / reset |
| 1 | 12V 4A center-tapped transformer | Stage 2 AC feed (3-wire secondary) |
| 1 | Rectifier & filter stage | Diodes/bridge + bulk/decoupling caps `[TBD]` |
| 1 | P-Channel MOSFET | High-side output protection (`Vds`/`Rds(on)` per load) |
| 1 | Gate bias / Zener clamp network | Protects P-FET `Vgs` + pull-up/down resistors |
| 1 | Voltage fine-tune pot (100kΩ) | Drafted in parallel with XL4016 voltage pot |
| 2 | 33kΩ resistor | Drafted end-stop/span limit on voltage fine-tune pot |
| 1 | Coarse current pot (10kΩ) | Drafted coarse current control |
| 1 | Fine current pot (1kΩ) | Drafted current fine-tune (verify vs 10kΩ/100kΩ option) |
| 2 | 330Ω resistor | Drafted end-stop limit on current fine-tune pot (verify on board) |
| - | Decoupling caps, connectors & wire | `[TBD - add exact values & gauges]` |
