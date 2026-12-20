# v1.2 Notes & Bench Verification Checklist

- **Display Format:** Current is shown as a 4-digit integer in mA (e.g., `1473`). Changing the potentiometer displays `activeLimit_mA` for `3000 ms`.
- **Filtering:** Potentiometer uses 32-sample averaging + EMA (`0.15` new / `0.85` prev). Display loop averages 16 `INA219` samples every `200 ms`.
- **Verify on Bench:**
  - Confirm `INA219` shunt resistor rating & calibration (`CURRENT_CAL_FACTOR`).
  - Confirm `GPIO10` MOSFET module logic level and switching speed under short-circuit tests.
  - Confirm `GPIO4` ADC attenuation (`ADC_11db`) headroom near `3.3V`.
