# FW_020 – Zephyr projects

Zephyr version and modules are pinned in [west.yml](west.yml) (Zephyr v4.5.0,
ST/ARM modules only). Every machine that builds these projects uses the same
versions by running `west update` against that file.

| Project | Board | What it does |
|---|---|---|
| [tmp1075_zephyr](tmp1075_zephyr/) | NUCLEO-G0B1RE | Reads the PCA_012 TMP1075 breakout over I2C |

## Workspace layout

The workspace top directory is the folder that contains this repo
(`~/dev/github`). Zephyr is downloaded next to the repo, not into it:

```
~/dev/github/
├── .west/                  west config for this machine (not in git)
├── smartsolder_src/         this repo (the manifest repository)
│   └── firmware/FW_020/west.yml
└── zephyr-ws/              downloaded by `west update` (not in git)
    ├── .venv/              Python venv with west + Zephyr requirements
    ├── zephyr/             Zephyr v4.5.0
    └── modules/hal/        cmsis, cmsis_6, stm32
~/zephyr-sdk-1.0.1/         ARM toolchain
```

## One-time setup on a new machine (Debian/Ubuntu)

About 2 GB of disk and 10–20 minutes, mostly downloading. The repo must be
cloned at `~/dev/github/smartsolder_src`; the user name doesn't matter.

```bash
# 1. Prerequisites
sudo apt install git cmake ninja-build device-tree-compiler python3-venv wget xz-utils file

# 2. Python venv with west
python3 -m venv ~/dev/github/zephyr-ws/.venv
source ~/dev/github/zephyr-ws/.venv/bin/activate
pip install west

# 3. Create the workspace from west.yml and download Zephyr + modules
cd ~/dev/github
west init -l --mf firmware/FW_020/west.yml smartsolder_src
west update --narrow -o=--depth=1
pip install -r zephyr-ws/zephyr/scripts/requirements-base.txt

# 4. ARM toolchain (installs to ~/zephyr-sdk-1.0.1)
cd zephyr-ws/zephyr && west sdk install -t arm-zephyr-eabi
```

For `west flash`, also install STM32CubeProgrammer in its default location
(`~/STMicroelectronics/STM32Cube/STM32CubeProgrammer`), or OpenOCD
(`sudo apt install openocd`, then `west flash -r openocd`), plus the ST-LINK
udev rules so flashing works without `sudo`.

## Daily use

```bash
source ~/dev/github/zephyr-ws/.venv/bin/activate
cd ~/dev/github/smartsolder_src/firmware/FW_020/<project>
west build -b <board> .
west flash
```

No `ZEPHYR_BASE` is needed: `west` finds Zephyr through `~/dev/github/.west`.

## Upgrading Zephyr

1. Change `revision:` in [west.yml](west.yml) and commit.
2. On each machine: `west update --narrow -o=--depth=1`, then
   `pip install -r ~/dev/github/zephyr-ws/zephyr/scripts/requirements-base.txt`.
3. Delete each project's `build/` folder and rebuild. A newer Zephyr may
   also need a newer SDK (`west sdk install`).

## Troubleshooting

- **CMake error mentioning an old path** (another machine's or a previous
  Zephyr location): the `build/` folder is stale. Delete it and build again.
- **Board from another vendor not found**: only ST modules are fetched. Add
  the HAL to `name-allowlist` in `west.yml` and run `west update`.
