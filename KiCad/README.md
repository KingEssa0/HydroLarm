# HydroLarm KiCad project

Open **HydroLarm.kicad_pro** in KiCad 10. The schematic and PCB now share the HydroLarm filename so KiCad opens them as one project. All symbols, footprints and referenced 3D models are included locally.

The external tare/setup button and its J3 connector, traces and silkscreen have been removed. GPIO0 is intentionally unused. Calibration and setup are planned through the Bluetooth app. The SuperMini's built-in BOOT and RESET switches remain part of that module.

## Hardware and connections

The 64 × 37 mm carrier uses a socketed ESP32-C3 SuperMini and SparkFun HX711 SEN-13879. USB-C power and programming connect through the SuperMini. Its USB 5 V output supplies the buzzer and HX711 analog supply; its regulated 3.3 V output supplies HX711 digital logic. GPIO4 connects to HX711 DOUT, GPIO3 to HX711 SCK, and GPIO1 controls the buzzer transistor.

| Connector | Pins |
| --- | --- |
| J1 load cell | 1 E+, 2 E−/GND, 3 A−, 4 A+ |
| J2 external active buzzer | 1 +5 V, 2 transistor-switched negative |

Use a two-wire 5 V active buzzer drawing at most 20 mA. See [parts.csv](parts.csv) for the remaining assembly specifications. Match purchased module pinouts to the schematic before assembly.

The M2 mounting holes are centered at (121.5, 133.5) and (161, 133.5) mm in KiCad coordinates, 39.5 mm apart. The module underside heights above the carrier front are 11 mm for the SuperMini and 11.5 mm for the HX711; compare the chosen headers and modules against these nominal CAD heights.

## 3D models

All 11 electronic footprints have STEP models, including the two modules, four female socket strips and male headers. H1 and H2 are bare mounting holes rather than electronic parts. The HX711 model already contains its two male header strips, which are represented once.

The modules use downloaded community CAD. Other packages and headers use standard KiCad library STEP files. Original source links, alignment offsets and model limitations are documented in [3dmodels/SOURCES.md](3dmodels/SOURCES.md). File inventory and hashes are recorded in [checks/model-audit.json](checks/model-audit.json). Model paths use `${KIPRJMOD}` and require no system-wide 3D library installation.

![Current PCB assembly](previews/board-sourced-models-isometric.png)

## Verification

- ERC: zero violations.
- DRC: zero violations and zero unconnected items.
- Schematic-to-PCB parity: zero issues.
- Connectivity audit: all 47 electrical pads match the schematic; 11 connected nets and 10 intentionally unused GPIO nets.

The reports are included in [checks](checks). These digital checks do not establish physical fit, radio performance or calibrated weighing accuracy; bench verification remains necessary.
