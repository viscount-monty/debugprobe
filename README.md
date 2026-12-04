# Debugprobe

Firmware source for the Raspberry Pi Debug Probe SWD/UART accessory. Configured on this branch for the **Waveshare RP2040-Zero**, and can also be built for the Raspberry Pi Debug Probe, Pico, or Pico 2.

## Waveshare RP2040-Zero Pinout

Viewing the board from the **top (component) side** with the **USB-C port at the top**:

| Function | RP2040-Zero Pin | Board Location | Target Connection / Notes |
| :--- | :--- | :--- | :--- |
| **5V** | `5V` | Left edge, pin 1 | USB VBUS 5V power output (optional) |
| **GND** | `GND` | Left edge, pin 2 | Target `GND` (required) |
| **3V3** | `3V3` | Left edge, pin 3 | Regulated 3.3V output from onboard LDO (optional) |
| **UART TX** | `GP4` (`UART1 TX`) | Right edge, pin 5 | Target `UART RX` (3.3V logic) |
| **UART RX** | `GP5` (`UART1 RX`) | Right edge, pin 6 | Target `UART TX` (3.3V logic) |
| **nRESET** | `GP1` | Right edge, pin 2 | Target `RUN` / `nRESET` (optional, active-low open-drain) |
| **SWCLK** | `GP2` | Right edge, pin 3 | Target `SWCLK` (SWD debug) |
| **SWDIO** | `GP3` | Right edge, pin 4 | Target `SWDIO` (SWD debug) |
| **Status LED** | `GP16` *(internal)* | Onboard WS2812 RGB LED | Serial/UART status indicator |

## Status LED

The onboard WS2812 RGB LED (`GP16`) indicates USB CDC serial port connection and UART TX/RX traffic:

| LED Color | Status |
| :--- | :--- |
| **Red** | Serial port is not currently open on the host (`DTR` de-asserted / power-on / disconnected) |
| **Yellow** | Serial port is open on the host (`DTR` asserted) and idle |
| **Green** | UART **TX** activity (Host &rarr; Target, or UART break) |
| **Blue** | UART **RX** activity (Target &rarr; Host) |
| **Cyan** *(Green + Blue)* | Simultaneous UART **TX** and **RX** activity |
| **Off** | Enumerated USB host is suspended (e.g. host PC asleep) |

> **Note:** Brightness (`PROBE_RGB_LED_BRIGHTNESS`, default `32`) and WS2812 byte order (`PROBE_RGB_LED_ORDER_RGB`, default `0` for standard GRB; set to `1` if a clone board has swapped red/green channels) can be adjusted in `include/board_waveshare_rp2040_zero_config.h`.

[Raspberry Pi Debug Probe product page](https://www.raspberrypi.com/products/debug-probe/)

[Raspberry Pi Pico product page](https://www.raspberrypi.com/products/raspberry-pi-pico/)

[Raspberry Pi Pico 2 product page](https://www.raspberrypi.com/products/raspberry-pi-pico-2/)

## Documentation

Debug Probe documentation can be found at the [Raspberry Pi documentation](https://www.raspberrypi.com/documentation/microcontrollers/debug-probe.html#about-the-debug-probe) and in the [Getting Started with Pico PDF](https://pip.raspberrypi.com/documents/RP-008276-DS).

## Hacking

For the purpose of making changes or studying of the code, you may want to compile the code yourself.

### Prerequisites

You need standard host build tools (`cmake`, `make`, `g++`, `python3`, `git`) and a standard **`arm-none-eabi-gcc` toolchain (GCC >= 8, recommended 9+)**.

Choose **one** of the following compiler options:

#### Option 1: System ARM GCC (Debian/Ubuntu/Mint)
```bash
sudo apt install cmake build-essential python3 git gcc-arm-none-eabi libnewlib-arm-none-eabi libstdc++-arm-none-eabi-newlib
```

#### Option 2: Existing PlatformIO ARM GCC Compiler
If PlatformIO is installed, it stores its ARM GCC toolchain under `~/.platformio/packages/toolchain-gccarmnoneeabi`.

1. Check the installed GCC version:
   ```bash
   ~/.platformio/packages/toolchain-gccarmnoneeabi/bin/arm-none-eabi-gcc --version
   ```
2. **GCC >= 8 is required.** If PlatformIO currently only has GCC 7.x installed (for example `7.2.1` from older nRF52 packages, which fails with `error: initializer element is not constant` in `src/tusb_edpt_handler.c`), install a newer ARM GCC toolchain side-by-side via PlatformIO:
   ```bash
   pio pkg install -g -t "platformio/toolchain-gccarmnoneeabi@^1.120301.0"
   ```
3. Point `PICO_TOOLCHAIN_PATH` to the compatible PlatformIO toolchain directory (check `ls -d ~/.platformio/packages/toolchain-gccarmnoneeabi*` if multiple versions are installed):
   ```bash
   export PICO_TOOLCHAIN_PATH="$HOME/.platformio/packages/toolchain-gccarmnoneeabi"
   # Or, if installed side-by-side as a versioned directory:
   # export PICO_TOOLCHAIN_PATH="$HOME/.platformio/packages/toolchain-gccarmnoneeabi@1.120301.0"
   ```

#### Option 3: Another Installed ARM GCC (e.g. Arduino Package)
Any standard GNU Arm Embedded Toolchain (GCC >= 8) works via `PICO_TOOLCHAIN_PATH`:
```bash
export PICO_TOOLCHAIN_PATH="$HOME/.arduino15/packages/rakwireless/tools/arm-none-eabi-gcc/9-2019q4"
```
> **Note:** Arduino-Pico's custom `pqt-gcc` toolchain (`~/.arduino15/packages/rp2040/tools/pqt-gcc/...`) is **not** compatible because its newlib is built with retargetable locking (`undefined reference to __retarget_lock_acquire_recursive`).

### Building the Firmware

First, clone the repository:
```bash
git clone https://github.com/raspberrypi/debugprobe
cd debugprobe
```

From the repository root, run `make`:
```bash
make
```

What `make` does automatically:
- Initializes the `freertos` git submodule if it isn't checked out yet.
- Uses your `PICO_SDK_PATH` (must be Pico SDK **2.3.0 or greater**) if set in the environment; otherwise automatically sets `PICO_SDK_FETCH_FROM_GIT=ON` to download the Pico SDK into `build/` on the first build (the first build takes ~1–2 minutes while fetching the SDK and building `picotool`).
- Creates `build/` and compiles `build/debugprobe_on_waveshare_rp2040_zero.uf2`.

You can then upload `build/debugprobe_on_waveshare_rp2040_zero.uf2` to your Waveshare RP2040-Zero via the UF2 bootloader (hold **BOOT**, press **RESET**).

> **Note:** If you change compilers (`PICO_TOOLCHAIN_PATH`) or switch after a failed CMake run, run `make clean` first so CMake doesn't reuse a stale cached compiler.

To override options or clean `build/` from the repo root:
```bash
make PICO_BOARD=pico
make PICO_BOARD=debug_probe
make PICO_SDK_PATH=/path/to/pico-sdk
make PICO_TOOLCHAIN_PATH=/path/to/arm-none-eabi-gcc
make clean
```

Alternatively, you can configure and build with CMake directly:
```bash
git submodule update --init --recursive
mkdir build
cd build
cmake -DPICO_SDK_FETCH_FROM_GIT=ON ..
make
```

## Building for the Raspberry Pi Debug Probe

To build for the official Raspberry Pi Debug Probe accessory, pass `-DPICO_BOARD=debug_probe`:
```bash
cmake -DPICO_BOARD=debug_probe ..
make
```

This will output `debugprobe.uf2`.

## Building for the Waveshare RP2040-Zero

On the `rp2040-zero` branch, `waveshare_rp2040_zero` is the default board target. You can also specify it explicitly:
```bash
cmake -DPICO_BOARD=waveshare_rp2040_zero ..
make
```

This builds `debugprobe_on_waveshare_rp2040_zero.uf2`.

## Building for the Pico 1

If you want to create the version that runs on the Pico, then you need to invoke `cmake` in the sequence above with the `-DPICO_BOARD=pico` option:
```bash
cmake -DPICO_BOARD=pico ..
```

This will build with the configuration for the Pico and call the output program `debugprobe_on_pico.uf2`, as opposed to `debugprobe.uf2` for the accessory hardware.

Note that if you first ran through the whole sequence to compile for the Debug Probe, then you don't need to start back at the top. You can just go back to the `cmake` step and start from there.

## Building for the Pico 2

If using an existing debugprobe clone:
- You must completely regenerate your build directory, or use a different one.
- You must also sync and update submodules.

```bash
git submodule sync
git submodule update --init --recursive
mkdir build-pico2
cd build-pico2
cmake -DPICO_BOARD=pico2 ../
```

This will build with the configuration for the Pico 2 and call the output program `debugprobe_on_pico2.uf2`.

## AutoBaud Mode

Mode which automatically detects and sets the UART baud rate as data arrives.

To enable AutoBaud, configure the USB CDC port to the following custom baud rate:
```
9728 (0x2600)
```
> **Note:** Some Linux serial tools cannot set custom baud values. PuTTY on Windows and any terminal that supports arbitrary baud rates works.

Changing the baud rate to any other value disables AutoBaud.

