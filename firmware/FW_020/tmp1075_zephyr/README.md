# FW_020 – TMP1075 on Zephyr (NUCLEO-G0B1RE)

Reads the PCA_012 TMP1075 breakout once a second with Zephyr's built-in
`ti,tmp1075` sensor driver, prints it on the ST-LINK virtual COM port and
toggles the green LED.

## Wiring (PCA_012 J1 → Nucleo)

| J1 pin | Signal | Nucleo        |
|--------|--------|---------------|
| 1      | VCC    | 3V3           |
| 2      | SDA    | D14 / PB9     |
| 3      | SCL    | D15 / PB8     |
| 4      | ALERT  | not connected |
| 5      | GND    | GND           |

J1 pin 1 is **VCC**, not GND. Reversing it destroys the TMP1075.

## Build and flash

First-time Zephyr setup on a machine: see [../README.md](../README.md).

```bash
source ~/dev/github/zephyr-ws/.venv/bin/activate
cd ~/dev/github/smartsolder_src/firmware/FW_020/tmp1075_zephyr
west build -b nucleo_g0b1re .
west flash            # over the Nucleo's USB cable (ST-LINK + STM32CubeProgrammer)
```

If the build fails with a CMake error mentioning another machine's path or an
old Zephyr location, delete `build/` and build again.

Serial console: `/dev/ttyACM0`, 115200 8N1, e.g. `picocom -b 115200 /dev/ttyACM0`.

Expected output:

```
Temperature: 23.125 C
```
