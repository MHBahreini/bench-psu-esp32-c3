# Wiring & Pinout — Bench PSU v1.2 (ESP32-C3 SuperMini)

## Power Tree
- **AC Input:** `~28V AC` transformer with primary fuse → bridge rectifier → bulk electrolytic filter capacitor(s).
- **Buck Stage:** Rectified/filtered DC bus → `XL4016` step-down module (`0–24V` adjustable output).
- **Logic Rail:** Dedicated/isolated `3.3V` feed for `ESP32-C3 SuperMini` and `ADC1` reference stability.

## Pin Map
- `GPIO0` — I2C `SDA` (`INA219`)
- `GPIO1` — I2C `SCL` (`INA219`)
- `GPIO2` — Fault reset button (`INPUT_PULLUP`, active `LOW` to GND)
- `GPIO3` — Voltage display `CLK` (`TM1637` / HW-069)
- `GPIO7` — Voltage display `DIO` (`TM1637` / HW-069)
- `GPIO5` — Current display `CLK` (`TM1637` / HW-069)
- `GPIO6` — Current display `DIO` (`TM1637` / HW-069)
- `GPIO4` — Current-limit potentiometer network (`ADC1`, with `100nF` capacitor to `GND`)
- `GPIO10` — Dual MOSFET cutoff control (`HIGH` = enabled, `LOW` = cut)

## Front-Panel Controls (4 Potentiometers + Series Resistors)
- **Voltage Set (Coarse + Fine):** Two potentiometers wired with series resistor(s) to the `XL4016` voltage adjustment path (replaces the onboard trimmer).
- **Current Limit (Coarse + Fine):** Two potentiometers wired with series resistor(s) between `3.3V` and `GND`, feeding `GPIO4` (`ADC1`) with a `100nF` filter capacitor to `GND`.

## Protection & Reference Notes
- **Voltage Calculation:** Uses `busVoltage_V + (shuntVoltage_mV / 1000.0)` for load voltage.
- **Potentiometer Scaling:** Inverted mapping (`1.0f - filteredAdc / 4095.0f`) over `20..3000 mA` with `25 mA` deadband.
- **Fault Cutoff:** Any fast current reading above `activeLimit_mA` sets `shortCircuitFault = true` and forces `GPIO10` `LOW` until reset via `GPIO2`.
