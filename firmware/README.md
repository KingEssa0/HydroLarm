# HydroLarm firmware

Minimal Arduino firmware for the ESP32-C3 SuperMini carrier. No external button is used.

| Connection | ESP32 pin |
| --- | --- |
| HX711 DOUT | GPIO4 |
| HX711 SCK | GPIO3 |
| Active buzzer transistor | GPIO1, HIGH turns it on |

## First setup

Connect through USB serial at 115200 baud, or Bluetooth using the commands below. With serial, send each command with a newline.

1. Leave the platform bare, let the reading settle for two seconds, then send `zero`.
2. Put the cup down **without water**, let it settle for two seconds, then send `cup`.
3. Send `interval 180` for a three-hour interval, or another positive whole number of minutes.

The first bare-platform reading is necessary to recognize zero when the cup is lifted. Both calibration readings and the interval are saved in flash. Once calibrated, `zero` and `cup` are locked; they reply `already calibrated`. Use the same cup afterward. Nothing is automatically tared at startup. Restarting the ESP32 starts a fresh interval using the saved settings.

## Reminder flow

- At the interval, a cup with water starts the drinking reminder. Lifting it silences the buzzer. Returning it with water resumes beeping. Returning it empty starts a quiet one-minute wait.
- If the interval ends with the cup already empty **or absent**, go straight to that same one-minute wait.
- Refill recognition requires **empty cup → no cup → cup with water**. This sequence is watched during the quiet minute too. Completing it early silently starts a fresh interval.
- Otherwise, after one minute the refill reminder beeps until that sequence completes. Lifting the cup during the refill reminder does **not** silence it.
- If the cup was absent when the wait began, an empty-cup reading must be seen before the lift and filled return count. Simply putting down an already-filled cup does not bypass the requested sequence.

The active buzzer pulses for 200 ms every second. This uses relative sensor readings, not grams: bare platform is 0 and the empty cup is 1. Readings within 10% of either reference count as absent/empty; above 1.10 counts as water. Small residual amounts inside that tolerance count as empty. A three-sample median and 300 ms settling time suppress brief weight changes. Adjust the tolerances in `include/reminder.h` after trying the actual cup and load cell.

If the HX711 stops producing valid readings for one second, the buzzer stays off until fresh readings return. Saved calibration is retained.

## Bluetooth

Device name: **HydroLarm**. The planned website can use this BLE UART service:

| Item | UUID |
| --- | --- |
| Service | `6e400001-b5a3-f393-e0a9-e50e24dcca9e` |
| Commands: write text | `6e400002-b5a3-f393-e0a9-e50e24dcca9e` |
| Replies/status: read or subscribe to notifications | `6e400003-b5a3-f393-e0a9-e50e24dcca9e` |

Commands: `zero`, `cup`, `interval 180`, `status`. Send one command at a time and wait for its reply. `ok zero`, `ok cup`, and `ok interval` acknowledge setup. `error: hold still` means the calibration readings were moving; `error: place cup` means there was too little change from the bare platform.

Status is sent once a second, for example `drink water 180` or `pause empty 180`. Phases are `wait`, `drink`, `pause`, and `refill`; cup states are `off`, `empty`, and `water`. Setup reports `setup zero`, `setup cup`, or `setup interval`. Settings can also be changed over serial. Changing the interval restarts a waiting timer; it does not cancel an active drinking/refill reminder.

## Build and upload

Open this folder in VS Code with PlatformIO, or run from this folder:

```sh
pio run
pio run -t upload
pio device monitor
```

The configuration targets a 4 MB ESP32-C3 SuperMini using the ESP32-C3-DevKitM-1 board definition and native USB CDC. It pins [PlatformIO Espressif32 6.12.0](https://github.com/platformio/platform-espressif32/tree/v6.12.0), Arduino-ESP32 2.0.17 supplied by that platform, and [bogde HX711 0.7.5](https://github.com/bogde/HX711/tree/0.7.5). BLE uses the Arduino core's included library. A website is not included in this firmware folder.

The reminder logic can also be checked without hardware:

```sh
c++ -std=c++11 -Wall -Wextra -Werror tests/reminder_test.cpp -o /tmp/hydrolarm-test
/tmp/hydrolarm-test
```

Validation: the ESP32-C3 build and the reminder-flow tests pass. The tests cover pickup/return, the empty-or-absent deadline, the one-minute delay, early refill, the required refill sequence and timer rollover. No firmware has been flashed or tested on physical hardware yet.
