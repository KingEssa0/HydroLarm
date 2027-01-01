# HydroLarm
A water alarm clock to help you stay hydrated.


This was a great project, and I found it really fun. I enjoyed the 3D modelling and the firmware coding the most; however, the schematics, PCB routing, and stuff were also pretty nice. I did have some challenges, though, like,e for example, because I didn't have the hardware, I wasn't able to fully test it out. Also, I needed to finish this project quickly because I had only a few days to do this, as I was not going to be able to work on it for a long time, so I had to work on it really fast. I loved it, especially when I conquered an obstacle; for example, when I was designing the 3d model, I had to position the USB cable so it would fit. I know it doesn't look perfect, and you can see a lot through that hole, but for my first prototype, I'm happy. I also built this because when I'm working, sometimes I don't realize how long I've gone without water, and even though there are apps out there that do this, I was tired of building software, and I wanted to try something hands-on. Also, this would allow me to use my dad's soldering iron (finally!!) so I could try soldering myself as well. I'mm quite surprised that my first prototype was built in a few days, but I know there's a lot more to come. I plan on making lots of these and starting to sell them, because I know a lot of people have the same problem as me; they need to be hydrated. Now, I know there are a lot of flaws, like someone could just put a rock down to count for the weight, or just take out the plug when it starts beeping, but this was designed for people who forget to drink water, not people who don't *want* to. Overall, I'mreallyy proud of what I've achieved and the things I've learned in only a few days, and can't wait to assemble and see the final product!


## CAD files

- [Full assembly STEP, including electronics](3D%20Files/HydroLarm-full-assembly.step)
- [Editable Autodesk Fusion source CAD (.f3d)](3D%20Files/HydroLarm-case.f3d)
- [Complete PCB assembly STEP](3D%20Files/HydroLarm-PCB-complete-centered.step)
- [KiCad source files](KiCad/)
- [Printable case and cup plate STL files](3D%20Files/)

The Fusion source contains the case, weighing plate, load-cell and fastener references, and the imported PCB assembly with electronic component models. The external setup button is removed. Wire harnesses are not modeled; load-cell and buzzer geometry are nominal references that need checking against the purchased parts.


## PCB fabrication files

- [KiCad schematic source](KiCad/HydroLarm.kicad_sch)
- [KiCad PCB layout source](KiCad/HydroLarm.kicad_pcb)
- [gerbers.zip — Gerber layers and Excellon drill files](KiCad/gerbers.zip)
- [Plated-hole drill file (.drl)](KiCad/HydroLarm-PTH.drl)
- [Non-plated mounting-hole drill file (.drl)](KiCad/HydroLarm-NPTH.drl)

The Gerbers are exported from the current button-free, two-layer board. The archive includes front/back copper, solder mask, silkscreen, the board outline, and separate plated/non-plated drill files. KiCad DRC reports zero violations and zero unconnected items.


## Firmware

The [ESP32-C3 firmware source and setup instructions](firmware/) are included. It reads the HX711 load cell, stores one-time cup calibration and the reminder interval, and controls the buzzer. Setup commands work over USB serial or BLE.

- [Main firmware](firmware/src/main.cpp)
- [Reminder logic](firmware/include/reminder.h)
- [PlatformIO build configuration](firmware/platformio.ini)
- [Reminder-flow tests](firmware/tests/reminder_test.cpp)

The firmware builds successfully and the reminder-flow tests pass. The Bluetooth setup website is not included.


## Project pictures

### Full assembly

![Full HydroLarm assembly in Fusion](images/full-assembly.png)

### Inside the case

![HydroLarm interior with PCB and load cell](images/assembly-interior.png)

### PCB

![PCB assembly with electronic component models](images/pcb-3d.png)

![Current button-free PCB layout exported from KiCad](images/pcb-layout.png)

### Schematic

![Current button-free KiCad schematic](images/schematic.png)

### Wiring diagram (Built with AI)

![HydroLarm power, load-cell and buzzer wiring](images/wiring-diagram.svg)
