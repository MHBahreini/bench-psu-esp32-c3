# Wiring & Power Domains

Status: **Draft — Verify Pins & Fine-Tune Networks on Bench**

## Power Rails
- **Main Power Stage:** XL4016 buck converter (target 0-24V output)
- **Stage 2 AC Input:** 12V center-tapped (3-wire) transformer feeding a rectifier & filter stage
- **Logic / Control Rail:** Dedicated isolated 3.3V supply for ESP32-C3 Super Mini
- **Sense / Display:** INA219 + dual HW-069 v1.2.1 modules

## Stage 2 — Transformer, Rectifier & P-Channel Protection
- **Transformer:** 12V-0-12V (center-tapped) secondary. Confirm rectifier topology (bridge vs. full-wave CT) and filter capacitor ratings `[TBD]`.
- **P-Channel MOSFET (Output Protection):** High-side output disconnect / reverse-polarity guard.
  - Keep `V_GS` within datasheet limits using a resistor divider / Zener clamp.
  - Drive via an appropriate level-shift / transistor stage rather than raw 3.3V GPIO headroom assumptions.
- **Grounding:** Keep power-stage return separate from logic/sensor ground up to the star point.

## Coarse & Fine-Tune Potentiometer Networks
- **Voltage Fine-Tune (parallel to XL4016 voltage pot):** 100kΩ pot with two 33kΩ end-stop/span resistors (lower-value pot acts as coarse, higher-value as fine).
- **Current Control & Fine-Tune:** 10kΩ coarse pot + 1kΩ fine pot with two 330Ω end-stop resistors (verify vs. optional 10kΩ/100kΩ standardization and `100nF` ADC filter cap).

## Pin Mapping (Verify Against Final Board)
- `INA219` I2C (`SDA` / `SCL`): `[TBD - confirm GPIO pins]`
- Current cutoff / sense `ADC`: `[TBD - confirm ADC1-compatible GPIO on ESP32-C3 Super Mini]`
- Reset switch input: `[TBD - confirm GPIO / EN wiring]`
- Dual low-side MOSFET & P-Channel protection control: `[TBD - confirm GPIO & driver polarity]`
