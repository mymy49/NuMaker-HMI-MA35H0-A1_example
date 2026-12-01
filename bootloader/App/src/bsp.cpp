/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#include <bsp.h>
#include <yss/instance.h>
#include <yss/debug.h>

/**
 * @file bsp.cpp
 * @brief Board Support Package (BSP) implementation for the NuMaker-HMI-MA35H0-A1 bootloader.
 */

/// 8 KB circular FIFO buffer for asynchronous UART0 log output.
Fifo msg(8 * 1024);

/// Global Winbond W25N04KWZEIR QSPI NAND flash driver instance.
W25N04KWZEIR nand;

/**
 * @details Initializes the board hardware in sequence:
 *          1. Initializes on-board Red/Green/Yellow LEDs via `led::initialize()`.
 *          2. Configures `PE14`/`PE15` as UART0 TX/RX and initializes `uart0` at 115200-8-N-1 with a 64-byte RX buffer.
 *          3. Configures `PD1`..`PD5` as high-slew-rate QSPI0 pins and initializes `qspi0` in master mode.
 *          4. Configures `PD0` as the NAND chip-select output pin and initializes `nand` (`W25N04KWZEIR`).
 * @see led::initialize()
 * @see Uart::initialize()
 * @see Quadspi::initialize()
 * @see QuadspiNandFlashMemory::initialize()
 * @todo None.
 * @bug The return value of `nand.initialize(nandConfig)` is not assigned to `result`, so `if (result != error_t::ERROR_NONE)` re-checks the prior `qspi0.initialize()` status instead.
 */
error_t initializeBoard(void)
{
	error_t result;

	// Step 1: Initialize on-board status LEDs
	led::initialize();

	// Step 2: Configure UART0 pins (PE14: TXD, PE15: RXD) and initialize UART0
	gpioE.lock();
	gpioE.setAsAltFunc(14, Gpio::PE14_UART0_TXD);
	gpioE.setAsAltFunc(15, Gpio::PE15_UART0_RXD);
	gpioE.unlock();
	
	Uart::config_t uart0Config =
	{
		Uart::MODE_NORMAL,		// mode_t mode: Normal full-duplex TX/RX mode
		115200,					// uint32_t baudrate: 115200 bps
		Uart::STOP_1BIT,		// stopbit_t stopbit: 1 stop bit
		Uart::PARITY_NONE,		// parityBit_t parity: No parity
		false,					// bool hwfc: Hardware flow control disabled
		nullptr,				// void *rcvBuf: Dynamically allocate receive buffer
		64,						// uint32_t rcvBufSize: 64-byte receive buffer
	};
	
	uart0.lock();
	uart0.enableClock();
	uart0.reset();
	result = uart0.initialize(uart0Config);
	uart0.enableInterrupt();
	uart0.unlock();

	if(result != error_t::ERROR_NONE)
		return result;

	// Step 3: Configure QSPI0 pins (PD1: CLK, PD2: MOSI0, PD3: MISO0, PD4: MOSI1, PD5: MISO1)
	gpioD.lock();
	gpioD.setAsAltFunc(1, Gpio::PD1_QSPI0_CLK, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
	gpioD.setAsAltFunc(2, Gpio::PD2_QSPI0_MOSI0, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
	gpioD.setAsAltFunc(3, Gpio::PD3_QSPI0_MISO0, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
	gpioD.setAsAltFunc(4, Gpio::PD4_QSPI0_MOSI1, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
	gpioD.setAsAltFunc(5, Gpio::PD5_QSPI0_MISO1, Gpio::AF_PUSH_PULL, Gpio::SLEWRATE_HIGH);
	gpioD.unlock();

	Quadspi::config_t qspi0Config = 
	{
		Quadspi::MODE_MAIN
	};

	qspi0.enableClock();
	result = qspi0.initialize(qspi0Config);
	qspi0.enableInterrupt();

	if(result != error_t::ERROR_NONE)
		return result;

	// Step 4: Configure PD0 as chip-select output and initialize W25N04KWZEIR QSPI NAND flash
	gpioD.setAsOutput(0);

	W25N04KWZEIR::config_t nandConfig = 
	{
		qspi0,
		{&gpioD, 0}
	};

	nand.initialize(nandConfig);
	if(result != error_t::ERROR_NONE)
		return result;

	return error_t::ERROR_NONE;
}

/**
 * @details Overrides the weak yss OS hook `initializeMultiCore()` for the bootloader.
 *          Secondary Cortex-A35 core initialization is intentionally left empty in the bootloader.
 * @see initializeBoard()
 * @todo None.
 * @bug None.
 */
void initializeMultiCore(void)
{

}

