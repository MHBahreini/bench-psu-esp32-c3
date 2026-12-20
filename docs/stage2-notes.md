# Stage 2 Design Notes — 12V CT Transformer & P-Channel Protection

Status: **Draft — Pending Bench Verification**

## Why P-Channel on the Output
- Provides high-side disconnect and reverse-polarity guarding on the load rail without lifting the measurement/logic ground reference.
- Pairs cleanly with overcurrent/short-circuit cutoff stages when gate clamping and reference limits are respected.

## Transformer & Rectifier Checks
- Verify secondary windings and continuity of the 12V-0-12V (3-wire) center tap before AC energization.
- Confirm whether the rectifier stage is configured as full-wave center-tapped or bridge + filter capacitors `[TBD]`.
- Measure rectified DC under light load and check thermal rise of diodes and bulk/decoupling capacitors.

## Gate Drive & Grounding Notes
- Keep `V_GS` within datasheet limits using a resistor divider and/or Zener clamp.
- Drive the P-Channel gate via a proper level-shift / transistor stage rather than relying on raw 3.3V GPIO assumptions.
- Confirm `GND` / `RTN` references join only at the intended star point before connecting external loads.

## Pre-Power Checklist
1. Inspect solder joints, polarity markings, and insulation clearances.
2. Verify continuity and absence of shorts between AC input, rectifier output, and logic ground.
3. Bring up with a current-limited source first and log any deviations in `calibration/notes.md`.
