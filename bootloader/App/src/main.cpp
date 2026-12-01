/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#include <stdio.h>
#include <yss.h>
#include <bsp.h>
#include <util/runtime.h>
#include <string.h>

/**
 * @file main.cpp
 * @brief Entry point and diagnostic threads for the NuMaker-HMI-MA35H0-A1 yss OS bootloader.
 */

/// Worker thread that blinks the Green status LED at 10 Hz (50 ms on / 50 ms off).
void thread_blinkGreen();

/// Worker thread that drains the global `msg` FIFO and transmits log bytes over UART0.
void thread_handleUartMsg();

/// Formats and enqueues the MA35H0 system/PLL clock frequencies to the UART0 log FIFO.
void printClockConfig();

/// Reads block 0, page 0 from QSPI NAND flash and dumps its contents in hexadecimal over UART0.
void printNandFlashHeader();

/// Enqueues a null-terminated string into the global `msg` FIFO, waiting for linear free space if needed.
void pushMsg(char *str);

/**
 * @details Initializes the yss OS kernel (`initializeYss()`) and board peripherals (`initializeBoard()`),
 *          spawns the LED heartbeat and UART log consumer threads, prints the bootloader banner,
 *          clock configuration, and NAND flash page 0 header dump, then yields indefinitely.
 * @see initializeBoard()
 * @see printClockConfig()
 * @see printNandFlashHeader()
 * @todo Implement application image loading and jump from NAND flash.
 * @bug None.
 */
int main(void) 
{
	char str[256];
	uint32_t len;
	error_t result;

	// Initialize yss OS kernel, clocks, and scheduler
	initializeYss();

	// Initialize board peripherals (LEDs, UART0, QSPI0, W25N04KWZEIR NAND flash)
	result = initializeBoard();
	if(result != error_t::ERROR_NONE)
	{
		// Halt on fatal board initialization error
		while(1);
	}

	// Start background LED heartbeat and UART0 message consumer threads
	thread::add(thread_blinkGreen, 4 * 1024);
	thread::add(thread_handleUartMsg, 4 * 1024);
	
	// Print bootloader startup banner, clock tree summary, and NAND header data
	sprintf(str, "\n\rStarts yss OS Bootloader\n");
	pushMsg(str);

	printClockConfig();

	printNandFlashHeader();

	// Idle loop yielding execution to worker threads
    while (1)
    {
		thread::yield();
    }
}

/**
 * @details Computes `strlen(str)` and polls `msg.getFreeLinearBufferSize()` under `msg.lock()` until
 *          strictly more than `len` contiguous free bytes are available, then pushes `str` into `msg`.
 *          Yields between retries so `thread_handleUartMsg()` can drain the FIFO.
 * @see thread_handleUartMsg()
 * @see Fifo::getFreeLinearBufferSize()
 * @todo None.
 * @bug None.
 */
void pushMsg(char *str)
{
	uint32_t len;
	uint32_t freeSpace;
	len = strlen(str);
	
	// Wait until enough contiguous linear space is available in the global message FIFO
	while(1)
	{
		msg.lock();
		freeSpace = msg.getFreeLinearBufferSize();
		if(freeSpace > len)
		{
			msg.push(str, len);
			msg.unlock();
			return;
		}
		msg.unlock();

		thread::yield();
	}
}

/**
 * @details Queries the MA35H0 clock controller for HXT, CAPLL, DDRPLL, SYSPLL, EPLL, CACLK,
 *          SYSCLK0, and SYSCLK1 frequencies in kHz and enqueues formatted lines via `pushMsg()`.
 * @see pushMsg()
 * @todo None.
 * @bug None.
 */
void printClockConfig()
{
	char str[256];

	// Print clock configuration header and each PLL / bus clock frequency in kHz
	sprintf(str, "\n\r##### Clock Configuration #####");
	pushMsg(str);

	sprintf(str, "\n\r- HXT\t\t: %7u kHz", clock.getHxtFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- CAPLL\t\t: %7u kHz", clock.getCapllClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- DDRPLL\t: %7u kHz", clock.getDdrpllClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- SYSPLL\t: %7u kHz", clock.getSyspllClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- EPLL\t\t: %7u kHz", clock.getEpllClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- CACLK\t\t: %7u kHz", clock.getCaClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- SYSCLK0\t: %7u kHz", clock.getSysclk0ClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- SYSCLK1\t: %7u kHz", clock.getSysclk1ClockFrequency() / 1000);
	pushMsg(str);
}

/**
 * @details Loads block 0, page 0 of the W25N04KWZEIR QSPI NAND flash into its internal page cache
 *          via `nand.readPageDataToCache(0, 0)` and dumps all `nand.getPageSize()` bytes in rows of
 *          4 bytes formatted as `[0xXXX]0xXX` via `pushMsg()`.
 * @see NandFlashMemory::readPageDataToCache()
 * @see NandFlashMemory::getCachePageData()
 * @todo None.
 * @bug None.
 */
void printNandFlashHeader()
{
	char str[256];
	uint8_t *cache;

	sprintf(str, "\n\n\r##### Quad-SPI Nand Flash Header Data #####\n\n\r");
	pushMsg(str);

	// Read block 0, page 0 into the NAND driver's internal cache buffer
	nand.readPageDataToCache(0, 0);
	cache = nand.getCachePageData();

	// Dump every byte in the page, inserting a newline every 4 bytes
	for(uint32_t i = 0; i < nand.getPageSize(); i++)
	{
		sprintf(str, "[0x%03X]0x%02X\t", i, cache[i]);
		pushMsg(str);
		if((i + 1) % 4 == 0)
		{
			sprintf(str, "\n\r");
			pushMsg(str);
		}
	}
}

/**
 * @details Periodically toggles the Green on-board LED every 50 ms as a visual bootloader heartbeat.
 * @see led::setGreen()
 * @todo None.
 * @bug None.
 */
void thread_blinkGreen()
{
	while(1)
	{
		// Turn Green LED on for 50 ms
		led::setGreen(true);
		thread::delay(50);

		// Turn Green LED off for 50 ms
		led::setGreen(false);
		thread::delay(50);
	}
}

/**
 * @details Continuously checks `msg.getStoredLinearBufferSize()` under `msg.lock()`. Whenever linear
 *          stored data is available, obtains the buffer pointer via `msg.getStoredBuffer()`, transmits
 *          it over `uart0` under `uart0.lock()`, and releases the consumed bytes via
 *          `msg.releaseStoredBuffer(len)`.
 * @see pushMsg()
 * @see Fifo::getStoredLinearBufferSize()
 * @see Uart::transmit()
 * @todo None.
 * @bug None.
 */
void thread_handleUartMsg()
{
	uint8_t *buf;
	uint32_t len;

	while(1)
	{
		// Lock FIFO and check for contiguous unread log bytes
		msg.lock();
		len = msg.getStoredLinearBufferSize();

		if(len > 0)
		{
			// Transmit the linear chunk over UART0 and release it from the FIFO
			buf = msg.getStoredBuffer();
			uart0.lock();	
			uart0.transmit(buf, len);
			uart0.unlock();
			msg.releaseStoredBuffer(len);
		}
		msg.unlock();

		thread::yield();
	}
}