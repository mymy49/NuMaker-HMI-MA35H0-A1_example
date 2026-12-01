/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#include "W25N.h"
#include <yss/scheduler.h>
#include <util/Timeout.h>

/**
 * @file module_W25N.cpp
 * @brief Implementation of the Winbond W25N QSPI NAND flash family driver.
 */

/// QSPI bus specification for the W25N family (52 MHz, 512 MB capacity, SPI Mode 0).
const Quadspi::specification_t W25N::mSpec = 
{
	//104000000,					//uint32_t maxFrequncy; ///< Maximum QSPI clock frequency supported by the connected device in Hz.
	52000000,					//uint32_t maxFrequncy; ///< Maximum QSPI clock frequency supported by the connected device in Hz.
	512 * 1024 * 1024,			//uint32_t capacity;    ///< Total addressable capacity of the connected device in bytes.
	Quadspi::CLOCK_MODE_MODE0	//clockMode_t clockMode;///< QSPI clock polarity and phase mode compatible with the device.
};

/// 1-wire 8-bit full-duplex QSPI data format used for single-byte command frames.
const Quadspi::dataform_t W25N::mControlByteForm = 
{
	Quadspi::BIT_WIDTH_DIR_FULL_SINGLE,	//bitWidthDir_t bitWidthDir;  ///< Single-wire full-duplex mode.
	Quadspi::DATA_WIDTH_8BIT,			//dataWidth_t dataWidth;      ///< 8-bit data frame.
	Quadspi::BIT_ORDER_MSB,				//bitOrder_t bitOrder;        ///< MSB-first bit order.
	Quadspi::BYTE_REORDER_DISABLE		//byteReorder_t byteReorder;  ///< Byte reordering disabled.
};

/// 1-wire 32-bit full-duplex QSPI data format used for 4-byte opcode + address/dummy frames.
const Quadspi::dataform_t W25N::mControlWordForm = 
{
	Quadspi::BIT_WIDTH_DIR_FULL_SINGLE,	//bitWidthDir_t bitWidthDir;  ///< Single-wire full-duplex mode.
	Quadspi::DATA_WIDTH_32BIT,			//dataWidth_t dataWidth;      ///< 32-bit data frame.
	Quadspi::BIT_ORDER_MSB,				//bitOrder_t bitOrder;        ///< MSB-first bit order.
	Quadspi::BYTE_REORDER_DISABLE		//byteReorder_t byteReorder;  ///< Byte reordering disabled.
};

/// 4-wire (Quad) 8-bit read-only QSPI data format used for Quad Output Fast Read payload reception.
const Quadspi::dataform_t W25N::mDataReceiveByteForm
{
	Quadspi::BIT_WIDTH_DIR_READ_QUAD,	//bitWidthDir_t bitWidthDir;  ///< Quad-wire read-only mode.
	Quadspi::DATA_WIDTH_8BIT,			//dataWidth_t dataWidth;      ///< 8-bit data frame.
	Quadspi::BIT_ORDER_MSB,				//bitOrder_t bitOrder;        ///< MSB-first bit order.
	Quadspi::BYTE_REORDER_DISABLE,		//byteReorder_t byteReorder;  ///< Byte reordering disabled.
};

/**
 * @details Default constructor; all hardware bindings are deferred until `QuadspiNandFlashMemory::initialize()`.
 * @see QuadspiNandFlashMemory::initialize()
 * @todo None.
 * @bug None.
 */
W25N::W25N()
{

}

/**
 * @details Locks the QSPI bus, applies `mSpec`, asserts CS low, transmits the 2-step Winbond software
 *          reset sequence (`ENABLE_RESET = 0x66` followed by `RESET_DEVICE = 0x99`) over 1-wire 8-bit SPI,
 *          deasserts CS high, unlocks the bus, and delays 1 ms (`thread::delay(1)`) to allow the internal
 *          reset (max 500 us) to complete.
 * @see W25N::readJedecId()
 * @todo None.
 * @bug None.
 */
error_t W25N::reset(void)
{
    error_t result;

    // 1. Lock QSPI bus, apply W25N timing specification, and assert chip select (active-low)
    mDev->lock();
	mDev->setSpecification(mSpec);
	mCsPin.port->setOutput(mCsPin.pin, false);

    // 2. Transmit the 2-step software reset sequence (0x66 -> 0x99)
    result = mDev->transmit(mControlByteForm, ENABLE_RESET);
    if (result != error_t::ERROR_NONE)
        goto error_handler;

    result = mDev->transmit(mControlByteForm, RESET_DEVICE);
    if (result != error_t::ERROR_NONE)
        goto error_handler;
    
error_handler:
	// Release chip select and unlock the QSPI bus
	mCsPin.port->setOutput(mCsPin.pin, true);
    mDev->unlock();

    // 3. Wait for internal reset completion (datasheet max tRST = 500 us, delay 1 ms)
    thread::delay(1);

    return result;
}

/**
 * @details Locks the QSPI bus, applies `mSpec`, asserts CS low, and sends a 32-bit frame containing
 *          `READ_JEDEC_ID (0x9F)` + 1 dummy byte + 2 clock bytes to capture the Manufacturer ID and
 *          upper Device ID byte (`(data & 0xFFFF) << 8`), followed by an 8-bit transfer to capture
 *          the lower Device ID byte (`data & 0xFF`).
 * @see W25N04KWZEIR::getJedecId()
 * @todo None.
 * @bug None.
 */
error_t W25N::readJedecId(uint32_t &des)
{
	error_t result;
	// Frame layout: [0x9F (cmd), 0xFF (dummy), 0xFF (MFR ID), 0xFF (DEV ID high)]
	uint32_t data = READ_JEDEC_ID << 24 | 0xFFFFFF;

	// Lock QSPI bus, apply timing specification, and assert CS low
	mDev->lock();
	mDev->setSpecification(mSpec);

	mCsPin.port->setOutput(mCsPin.pin, false);

	// Shift out opcode + dummy byte and receive the first 2 JEDEC ID bytes
	result = mDev->transfer(mControlWordForm, data);
	if (result != error_t::ERROR_NONE)
		goto error_handler;

	des = (data & 0xFFFF) << 8;

	// Clock in the 3rd (LSB) JEDEC ID byte
	result = mDev->transfer(mControlByteForm, data);
								    
	des |= data & 0xFF;

error_handler:
	// Deassert CS high and unlock the QSPI bus
	mCsPin.port->setOutput(mCsPin.pin, true);
	mDev->unlock();

	return result;
}

/**
 * @details Loads `(block, page)` from the NAND flash array into the W25N internal page buffer via
 *          `transmitPageDataRead()`, polls `waitUntilReady(10)` until the read operation finishes,
 *          and reads `mPageSize` bytes starting from column 0 via `transmitFastReadQuadOutput()`.
 * @see W25N::transmitPageDataRead()
 * @see W25N::waitUntilReady()
 * @see W25N::transmitFastReadQuadOutput()
 * @todo None.
 * @bug None.
 */
error_t W25N::readPageData(uint32_t block, uint16_t page, uint8_t *des)
{
	error_t result;
	
	// Step 1: Transfer the target page from the flash array into the on-chip cache buffer
	result = transmitPageDataRead(block, page);
	if(result != error_t::ERROR_NONE)
		goto error_handler;

	// Step 2: Poll SR3 BUSY bit until array-to-cache transfer completes (10 ms timeout)
	result = waitUntilReady(10);
	if(result != error_t::ERROR_NONE)
		goto error_handler;

	// Step 3: Read the main page data starting at column address 0 using Quad Output Fast Read
	result = transmitFastReadQuadOutput(0, des, mPageSize);
	if(result != error_t::ERROR_NONE)
		goto error_handler;

error_handler :
	
	return result;
}

/**
 * @details Loads `(block, page)` from the NAND flash array into the W25N internal page buffer via
 *          `transmitPageDataRead()`, polls `waitUntilReady(10)`, and reads the spare (OOB) region
 *          starting at column offset `mPageSize` via `transmitFastReadQuadOutput()`.
 * @see W25N::readPageData()
 * @see W25N::transmitFastReadQuadOutput()
 * @todo None.
 * @bug Calls `transmitFastReadQuadOutput(mPageSize, des, mPageSize)` with `mPageSize` instead of
 *      `mSpareSize`, which can overflow a caller buffer sized to `mSpareSize` bytes.
 */
error_t W25N::readPageSpare(uint32_t block, uint16_t page, uint8_t *des)
{
	error_t result;

	// Step 1: Transfer the target page (main + spare) into the on-chip cache buffer
	result = transmitPageDataRead(block, page);
	if(result != error_t::ERROR_NONE)
		goto error_handler;

	// Step 2: Poll SR3 BUSY bit until array-to-cache transfer completes (10 ms timeout)
	result = waitUntilReady(10);
	if(result != error_t::ERROR_NONE)
		goto error_handler;

	// Step 3: Read from the spare area starting at column offset mPageSize
	result = transmitFastReadQuadOutput(mPageSize, des, mPageSize);
	if(result != error_t::ERROR_NONE)
		goto error_handler;

error_handler :

	return result;
}

/**
 * @details Builds a 32-bit command frame containing `PAGE_DATA_READ (0x13)` in bits [31:24],
 *          the block address in bits [17:6], and the page index in bits [4:0], then transmits it
 *          over 1-wire SPI while holding CS low and the QSPI bus locked.
 * @see W25N::readPageData()
 * @see W25N::readPageSpare()
 * @todo None.
 * @bug Masks `page` with `0x1F` (5 bits, 0..31) instead of `0x3F` (6 bits, 0..63), which prevents
 *      addressing pages 32..63 on 64-page-per-block devices such as `W25N04KWZEIR`.
 */
error_t W25N::transmitPageDataRead(uint32_t block, uint32_t page)
{
	error_t result;
	// Pack opcode (0x13) and row address (block << 6 | page) into a 32-bit frame
	uint32_t data = (PAGE_DATA_READ << 24) | ((block & 0xFFF) << 6) | (page & 0x1F);
	
	// Lock bus, apply specification, assert CS, send command, and release CS/bus
	mDev->lock();
	mDev->setSpecification(mSpec);
	mCsPin.port->setOutput(mCsPin.pin, false);

	result = mDev->transfer(mControlWordForm, data);

	mCsPin.port->setOutput(mCsPin.pin, true);
	mDev->unlock();

	return result;
}

/**
 * @details Locks the QSPI bus, asserts CS low, transmits a 32-bit header containing
 *          `FAST_READ_QUAD_OUTPUT (0x6B)`, the 16-bit column address, and 1 dummy byte (`0xFF`)
 *          over 1-wire SPI, then switches to 4-wire Quad read mode (`mDataReceiveByteForm`) to
 *          receive `count` bytes directly into `des` via PDMA.
 * @see W25N::readPageData()
 * @see W25N::readPageSpare()
 * @todo Check the return status of the first `mDev->transfer()` call before starting the Quad data phase.
 * @bug None.
 */
error_t W25N::transmitFastReadQuadOutput(uint32_t column, uint8_t *des, uint32_t count)
{
	error_t result;
	// Pack opcode (0x6B), 16-bit column address, and 8 dummy clock bits (0xFF)
	uint32_t data = (FAST_READ_QUAD_OUTPUT << 24) | ((column & 0xFFFF) << 8) | 0xFF;
	
	// Lock bus, apply specification, and assert CS low for both command and data phases
	mDev->lock();
	mDev->setSpecification(mSpec);
	mCsPin.port->setOutput(mCsPin.pin, false);

	// Phase 1: Send 1-wire command + column address + dummy byte
	result = mDev->transfer(mControlWordForm, data);
	// Phase 2: Receive count bytes over 4-wire Quad SPI into des
	result = mDev->transfer(mDataReceiveByteForm, des, count);

	// Deassert CS high and unlock the QSPI bus
	mCsPin.port->setOutput(mCsPin.pin, true);
	mDev->unlock();

	return result;
}

/**
 * @details Sends a 32-bit frame `[READ_STATUS_REGISTER (0x0F), regAddr, 0xFF, 0xFF]` over 1-wire
 *          SPI and stores the received status byte into `des`.
 * @see W25N::waitUntilReady()
 * @todo None.
 * @bug None.
 */
error_t W25N::readStatusRegister(uint8_t regAddr, uint8_t &des)
{
	error_t result;
	uint32_t data;

	// Lock QSPI bus, apply specification, and assert CS low
	mDev->lock();
	mDev->setSpecification(mSpec);
	mCsPin.port->setOutput(mCsPin.pin, false);

	// Transmit opcode (0x0F), register address, and dummy clocks to read the register byte
	data = (READ_STATUS_REGISTER << 24) | (regAddr << 16) | 0xFFFF ;
	result = mDev->transfer(mControlWordForm, data);
	if (result != error_t::ERROR_NONE)
		goto error_handler;

	des = data;

error_handler:
	// Release CS high and unlock the QSPI bus
	mCsPin.port->setOutput(mCsPin.pin, true);
	mDev->unlock();
	return result;
}

/**
 * @details Creates a `Timeout` timer for `timeoutMs` milliseconds and repeatedly yields the thread
 *          and reads `SR3_STATUS`. Returns `ERROR_NONE` once `SR3_BUSY_MSK` clears, `TIMEOUT` if
 *          `tout.isTimeout()` expires, or any QSPI error returned by `readStatusRegister()`.
 * @see W25N::readStatusRegister()
 * @todo None.
 * @bug None.
 */
error_t W25N::waitUntilReady(uint32_t timeoutMs)
{
	Timeout tout(timeoutMs);
	error_t result;
	uint8_t status;

	// Poll SR3 BUSY flag while yielding to other yss OS threads
	while (1)
	{
		thread::yield();

		result = readStatusRegister(SR3_STATUS, status);
		if (result != error_t::ERROR_NONE)
			return result;
		if ((status & SR3_BUSY_MSK) == 0)
			return error_t::ERROR_NONE;
		if (tout.isTimeout())
			return error_t::TIMEOUT;
	}
}