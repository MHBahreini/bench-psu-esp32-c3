# Bill of Materials (BOM) — Bench PSU v1.2

| Category | Item | Qty | Notes |
|---|---|---|---|
| MCU | ESP32-C3 SuperMini | 1 | Main controller |
| Sensor | INA219 module | 1 | I2C voltage & current sensing (`SDA=GPIO0`, `SCL=GPIO1`) |
| Displays | HW-069 4-digit 7-segment (TM1637) | 2 | Voltage (`CLK=3, DIO=7`) & Current/Limit (`CLK=5, DIO=6`) |
| Buck Converter | XL4016 step-down module | 1 | Fed from ~28V transformer + rectifier + filter cap |
| Cutoff Stage | Dual MOSFET switch module | 1 | Controlled by `GPIO10` (`HIGH`=ON, `LOW`=OFF) |
| Reverse Polarity | P-channel MOSFET (IRF9540 / 4905) | 1 | With `10kΩ` resistor & `12V` Zener clamp |
| Setpoint Input | 10kΩ potentiometer + 100nF cap | 1 set | `GPIO4` (ADC1), cap to GND |
| Reset Input | Momentary push button | 1 | `GPIO2` (`INPUT_PULLUP`, active `LOW`) |
| Power Input | ~28V transformer + rectifier/filter | 1 set | Verify thermal & mains safety ratings |
