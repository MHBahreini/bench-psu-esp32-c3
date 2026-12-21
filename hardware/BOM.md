# Bill of Materials (BOM) — Bench PSU v1.2

| Category | Item | Qty | Notes |
|---|---|---|---|
| MCU | ESP32-C3 SuperMini | 1 | Main controller (isolated/clean `3.3V` rail) |
| Transformer | Step-down AC transformer (~28V AC) | 1 | Primary AC input; verify VA rating & primary/secondary fusing |
| Rectifier | Bridge rectifier module / discrete diodes | 1 set | Full-wave rectification after `~28V AC` transformer |
| Filter Stage | Bulk electrolytic filter capacitor(s) | 1 set | Smoothing after rectifier (rated with voltage headroom above DC peak) |
| Buck Converter | XL4016 step-down module | 1 | Fed from rectified & filtered DC bus |
| Sensor | INA219 module | 1 | I2C voltage & current sensing (`SDA=GPIO0`, `SCL=GPIO1`) |
| Displays | HW-069 4-digit 7-segment (TM1637) | 2 | Voltage (`CLK=3, DIO=7`) & Current/Limit (`CLK=5, DIO=6`) |
| Cutoff Stage | Dual MOSFET switch module | 1 | Controlled by `GPIO10` (`HIGH`=ON, `LOW`=OFF) |
| Reverse Polarity | P-channel MOSFET (IRF9540 / 4905) | 1 | With `10kΩ` resistor & `12V` Zener clamp |
| Voltage Controls | Voltage Coarse + Fine potentiometers | 2 | Replaces onboard `XL4016` trimmer; paired with series resistor(s) (verify values on bench) |
| Current Controls | Current Coarse + Fine potentiometers | 2 | `GPIO4` (`ADC1`) current-limit setpoint with `100nF` cap to GND |
| Fine-Tune Resistors | Series resistors for Coarse/Fine scaling | 1 set | Document exact Ω values for voltage & current branches after bench verification |
| Reset Input | Momentary push button | 1 | `GPIO2` (`INPUT_PULLUP`, active `LOW`) |
| Protection & Misc | Fuses, holders, terminals, enclosure, wiring | 1 set | Primary AC fuse + secondary/output protection |
