# Wiring & Pinout — Bench PSU v1.2 (ESP32-C3 SuperMini)

## Pin Map
- `GPIO0` — I2C `SDA` (`INA219`)
- `GPIO1` — I2C `SCL` (`INA219`)
- `GPIO2` — Fault reset button (`INPUT_PULLUP`, active `LOW` to GND)
- `GPIO3` — Voltage display `CLK` (`TM1637` / HW-069)
- `GPIO7` — Voltage display `DIO` (`TM1637` / HW-069)
- `GPIO5` — Current display `CLK` (`TM1637` / HW-069)
- `GPIO6` — Current display `DIO` (`TM1637` / HW-069)
- `GPIO4` — Current limit potentiometer (`ADC1`, `10kΩ` between `3.3V` & `GND`, `100nF` to `GND`)
- `GPIO10` — Dual MOSFET cutoff control (`HIGH` = enabled, `LOW` = cut)

## Protection & Reference Notes
- **Voltage Calculation:** Uses `busVoltage_V + (shuntVoltage_mV / 1000.0)` for load voltage.
- **Potentiometer Scaling:** Inverted mapping (`1.0f - filteredAdc / 4095.0f`) over `20..3000 mA` with `25 mA` deadband.
- **Fault Cutoff:** Any fast current reading above `activeLimit_mA` sets `shortCircuitFault = true` and forces `GPIO10` `LOW` until reset via `GPIO2`.
