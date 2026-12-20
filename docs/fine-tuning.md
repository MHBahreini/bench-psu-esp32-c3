# Fine-Tuning & Calibration — Bench PSU v1.2

## 1. Current Calibration (`CURRENT_CAL_FACTOR`)
- Connect a known multimeter in series with the output under a stable load (e.g., 500 mA and 1500 mA).
- Compute `CURRENT_CAL_FACTOR = I_meter_mA / I_ina219_mA` and update the constant in `bench_psu_c3.ino`.

## 2. ADC & Potentiometer Deadband (`GPIO4`)
- Verify the voltage swing at `GPIO4` with `ADC_11db` attenuation so the top end does not clip before `3.3V`.
- If the displayed limit jitters at rest, increase `POT_DEADBAND_MA` (default `25.0 mA`) or `ADC_SAMPLES` (default `32`).
- If the limit feels sluggish while turning the knob, adjust the EMA blend (`0.15` / `0.85`).

## 3. Short-Circuit Trip & MOSFET Stage (`GPIO10`)
- Confirm the `MOSFET_CTRL_PIN` active polarity (`HIGH` = ON, `LOW` = OFF) on the dual MOSFET module before full-load testing.
- Verify `RESET_BTN_PIN` (`GPIO2`) debounce behavior after a trip and check for nuisance trips caused by capacitive inrush currents.
