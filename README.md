# NuMaker-HMI-MA35H0-A1_example

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Doxygen Docs](https://img.shields.io/badge/Docs-GitHub%20Pages-brightgreen.svg)](https://mymy49.github.io/NuMaker-HMI-MA35H0-A1_example/)

Example projects, bootloader, J-Link debug helper, and peripheral device drivers for the Nuvoton **NuMaker-HMI-MA35H0-A1** development board powered by **yss OS**.

---

## Overview & Key Features

This repository provides ready-to-build embedded applications and reusable device drivers targeting the Nuvoton MA35H0 (dual-core ARM Cortex-A35, AArch64) running on [yss OS](https://github.com/mymy49/yss):

- **Bootloader (`bootloader/`)**
  - Initializes on-board LEDs, UART0 (115200 bps), QSPI0 (Master mode with dual TX/RX PDMA), and the Winbond W25N04KWZEIR 4Gb QSPI NAND flash.
  - Uses an 8 KB circular `Fifo` with a dedicated consumer thread (`thread_handleUartMsg`) for non-blocking UART0 logging.
  - Prints the MA35H0 PLL/bus clock tree (`HXT`, `CAPLL`, `DDRPLL`, `SYSPLL`, `EPLL`, `CACLK`, `SYSCLK0`, `SYSCLK1`) and dumps block 0, page 0 header data from QSPI NAND flash.
  - Drives a 10 Hz Green LED heartbeat thread (`thread_blinkGreen`).
- **J-Link Debug Helper (`debug/`)**
  - Early bare-metal initialization (`initializeSystem()` on Core 0) that routes `PG11`–`PG15` to JTAG alternate functions and illuminates the Red LED (`PN6`) to indicate J-Link readiness.
  - Parks Core 1 (`initializeSystem1()`) polling `SYS->CA35WRBADR1` for a warm-boot reset address.
- **Multi-Threaded LED Sample (`SampleCode/example/`)**
  - Demonstrates yss OS preemptive multi-threading by spawning three independent threads blinking the Red (1 Hz), Green (2 Hz), and Yellow (4 Hz) on-board LEDs.
- **Reusable Board Device Drivers (`common/dev/`)**
  - `W25N`: Winbond W25N QSPI NAND flash family driver inheriting from `QuadspiNandFlashMemory` (`yss` HAL), supporting 2-step reset, JEDEC ID read, SR3 busy polling, and Quad Output Fast Read (`0x6B`).
  - `W25N04KWZEIR`: Concrete 4Gb (512 MB, 4096 blocks × 64 pages × 2048 B + 128 B spare, JEDEC ID `0xEFBA23`) QSPI NAND flash driver.
  - `led`: Active-low GPIO control namespace for the board's Red, Green, and Yellow status LEDs.

---

## Development Environment & Hardware Specifications

### Target Hardware & Toolchain

| Item | Specification |
| :--- | :--- |
| **Target Board** | Nuvoton NuMaker-HMI-MA35H0-A1 |
| **Target SoC** | Nuvoton MA35H04F764C (Dual-core ARM Cortex-A35, ARMv8-A / AArch64) |
| **On-Board NAND Flash** | Winbond W25N04KWZEIR (4Gb / 512 MB QSPI NAND Flash) |
| **RTOS / Framework** | [yss OS](https://github.com/mymy49/yss) (Git submodule at `yss/`) |
| **IDE & Compiler** | SEGGER Embedded Studio for ARM (GCC / ARM64) |
| **Debug Probe** | SEGGER J-Link (with `common/MA35.JLinkScript`) |

### Pin Map & Hardware Connections

| Peripheral / Function | Pin | Signal / Alternate Function | Notes |
| :--- | :--- | :--- | :--- |
| **UART0 (Console)** | `PE14` | `PE14_UART0_TXD` | 115200 bps, 8-N-1 |
| **UART0 (Console)** | `PE15` | `PE15_UART0_RXD` | 64-byte RX ring buffer |
| **QSPI0 (W25N04KWZEIR)** | `PD0` | GPIO Output (`CS#`) | Software-controlled active-low chip select |
| **QSPI0 (W25N04KWZEIR)** | `PD1` | `PD1_QSPI0_CLK` | Push-pull, High slew rate (up to 52 MHz) |
| **QSPI0 (W25N04KWZEIR)** | `PD2` | `PD2_QSPI0_MOSI0` | IO0, Push-pull, High slew rate |
| **QSPI0 (W25N04KWZEIR)** | `PD3` | `PD3_QSPI0_MISO0` | IO1, Push-pull, High slew rate |
| **QSPI0 (W25N04KWZEIR)** | `PD4` | `PD4_QSPI0_MOSI1` | IO2, Push-pull, High slew rate |
| **QSPI0 (W25N04KWZEIR)** | `PD5` | `PD5_QSPI0_MISO1` | IO3, Push-pull, High slew rate |
| **Status LED (Red)** | `PN6` | GPIO Output | Active-low |
| **Status LED (Green)** | `PN7` | GPIO Output | Active-low |
| **Status LED (Yellow)** | `PN10` | GPIO Output | Active-low |
| **JTAG (Debug Helper)** | `PG11`–`PG15` | `SYS->GPG_MFPH` (MFP = `0x3`) | Configured in `debug/App/src/bsp.cpp` |

---

## Repository Structure

```text
NuMaker-HMI-MA35H0-A1_example/
├── bootloader/          # Bootloader project (UART0 logging, QSPI0 + W25N04KWZEIR)
├── debug/               # J-Link debug attachment helper project
├── SampleCode/example/  # Multi-threaded LED blink example
├── common/
│   ├── dev/             # Board device drivers (W25N, W25N04KWZEIR, led)
│   └── MA35.JLinkScript # J-Link initialization script for MA35H0
├── CMSIS/               # ARM Core_A & Nuvoton MA35H0 CMSIS headers/sources
├── Documents/           # Datasheets, TRM, and board user manual
└── yss/                 # yss OS submodule
```

---

## Installation & Build Instructions

### 1. Clone Repository with Submodules

```bash
git clone --recursive https://github.com/mymy49/NuMaker-HMI-MA35H0-A1_example.git
cd NuMaker-HMI-MA35H0-A1_example
```

If you have already cloned the repository without `--recursive`, initialize the `yss` submodule:

```bash
git submodule update --init --recursive
```

### 2. Build & Flash with SEGGER Embedded Studio

1. Open the desired project file in **SEGGER Embedded Studio**:
   - Bootloader: `bootloader/bootloader.emProject`
   - J-Link Debug Helper: `debug/debug.emProject`
   - LED Blink Example: `SampleCode/example/example.emProject`
2. Select the target build configuration (`Debug` or `Release`).
3. Build the project (**Build → Build `<project>`** or `F7`).
4. Connect a SEGGER J-Link probe to the NuMaker-HMI-MA35H0-A1 board (each project automatically loads `common/MA35.JLinkScript`) and launch a debug/download session (**Debug → Go** or `F5`).

---

## Quick Start & Usage Example

### Initializing UART0, QSPI0, and W25N04KWZEIR NAND Flash

The following snippet (from `bootloader/App/src/bsp.cpp` and `bootloader/App/src/main.cpp`) demonstrates board initialization, reading a page from QSPI NAND flash, and transmitting log data asynchronously through a `Fifo` over UART0:

```cpp
#include <stdio.h>
#include <string.h>
#include <yss.h>
#include <bsp.h>

Fifo msg(8 * 1024);
W25N04KWZEIR nand;

error_t initializeBoard(void)
{
    error_t result;

    led::initialize();

    // Configure UART0 (115200 bps, 8-N-1)
    gpioE.lock();
    gpioE.setAsAltFunc(14, Gpio::PE14_UART0_TXD);
    gpioE.setAsAltFunc(15, Gpio::PE15_UART0_RXD);
    gpioE.unlock();

    Uart::config_t uart0Config = {
        Uart::MODE_NORMAL,
        115200,
        Uart::STOP_1BIT,
        Uart::PARITY_NONE,
        false,
        nullptr,
        64
    };

    uart0.lock();
    uart0.enableClock();
    uart0.reset();
    result = uart0.initialize(uart0Config);
    uart0.enableInterrupt();
    uart0.unlock();
    if (result != error_t::ERROR_NONE)
        return result;

    // Configure QSPI0 (Master mode)
    gpioD.lock();
    gpioD.setAsAltFunc(1, Gpio::PD1_QSPI0_CLK, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
    gpioD.setAsAltFunc(2, Gpio::PD2_QSPI0_MOSI0, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
    gpioD.setAsAltFunc(3, Gpio::PD3_QSPI0_MISO0, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
    gpioD.setAsAltFunc(4, Gpio::PD4_QSPI0_MOSI1, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
    gpioD.setAsAltFunc(5, Gpio::PD5_QSPI0_MISO1, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
    gpioD.unlock();

    Quadspi::config_t qspi0Config = { Quadspi::MODE_MAIN };
    qspi0.enableClock();
    result = qspi0.initialize(qspi0Config);
    qspi0.enableInterrupt();
    if (result != error_t::ERROR_NONE)
        return result;

    // Initialize W25N04KWZEIR QSPI NAND flash (CS = PD0)
    gpioD.setAsOutput(0);
    W25N04KWZEIR::config_t nandConfig = {
        qspi0,
        {&gpioD, 0}
    };
    return nand.initialize(nandConfig);
}

void thread_handleUartMsg(void)
{
    while (1)
    {
        msg.lock();
        uint32_t len = msg.getStoredLinearBufferSize();
        if (len > 0)
        {
            uint8_t *buf = msg.getStoredBuffer();
            uart0.lock();
            uart0.transmit(buf, len);
            uart0.unlock();
            msg.releaseStoredBuffer(len);
        }
        msg.unlock();

        thread::yield();
    }
}

int main(void)
{
    initializeYss();
    if (initializeBoard() != error_t::ERROR_NONE)
        while (1);

    thread::add(thread_handleUartMsg, 4 * 1024);

    // Read block 0, page 0 into internal cache
    nand.readPageDataToCache(0, 0);
    uint8_t *cache = nand.getCachePageData();
    (void)cache;

    while (1)
    {
        thread::yield();
    }
}
```

---

## Documentation & References

- **Project API Documentation (Doxygen / GitHub Pages)**: [https://mymy49.github.io/NuMaker-HMI-MA35H0-A1_example/](https://mymy49.github.io/NuMaker-HMI-MA35H0-A1_example/)
- **yss OS API Documentation**: [https://mymy49.github.io/yss/](https://mymy49.github.io/yss/)
- **Reference Manuals (`Documents/`)**:
  - `en-us--DS_MA35H0_Series_EN_Rev1.08.pdf` — Nuvoton MA35H0 Series Datasheet
  - `en-us--TRM_MA35H0_Series_EN_Rev1.08.pdf` — Nuvoton MA35H0 Series Technical Reference Manual
  - `en-us--UM_NuMaker_HMI_MA35H0_A1_A2_EN_Rev1.06.pdf` — NuMaker-HMI-MA35H0-A1/A2 User Manual
  - `W25N04KW_Ver_C_8-12-22.pdf` — Winbond W25N04KW 4Gb QSPI NAND Flash Datasheet

---

## License & Author

- **License**: This project is licensed under the [MIT License](LICENSE).
- **Author**: Yoon-Ki Hong
