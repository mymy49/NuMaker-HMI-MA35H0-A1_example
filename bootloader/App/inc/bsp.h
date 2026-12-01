/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#ifndef BSP__H_
#define BSP__H_

#include <stdint.h>
#include <dev/led.h>
#include <util/Fifo.h>
#include <dev/W25N04KWZEIR.h>

/**
 * @file bsp.h
 * @brief Board Support Package (BSP) declarations for the NuMaker-HMI-MA35H0-A1 bootloader.
 */

/// Global 8 KB FIFO buffer used to queue asynchronous UART0 log messages.
extern Fifo msg;

/// Global Winbond W25N04KWZEIR QSPI NAND flash driver instance.
extern W25N04KWZEIR nand;

/**
 * @brief Initializes on-board peripherals (LEDs, UART0, QSPI0, and W25N04KWZEIR NAND flash).
 *
 * @param None.
 * @return error_t Returns `ERROR_NONE` on success, or an error code if peripheral initialization fails.
 * @author Yoon-Ki Hong
 * @date 2026-12-02
 * @warning Must be called after `initializeYss()` so clocks, GPIO, DMA, and scheduler services are ready.
 * @note Configures `PE14`/`PE15` for UART0, `PD1`..`PD5` for QSPI0, and `PD0` as the NAND flash chip-select pin.
 * @pre `initializeYss()` has completed successfully.
 * @post LEDs, UART0 (115200 bps), QSPI0, and the W25N04KWZEIR NAND flash device are initialized.
 * @deprecated None.
 */
error_t initializeBoard(void);

#endif
