/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#ifndef YSS_MOD_QSFLASH_W25N__H_
#define YSS_MOD_QSFLASH_W25N__H_

#include <drv/Quadspi.h>
#include <hal/QuadspiNandFlashMemory.h>

/**
 * @file W25N.h
 * @brief Winbond W25N series QSPI NAND flash memory family driver header file.
 */

/**
 * @class W25N
 * @brief Device driver base class for the Winbond W25N QSPI NAND flash memory family.
 *
 * @details
 * This class inherits from `QuadspiNandFlashMemory` (defined in the `yss` submodule `<hal/QuadspiNandFlashMemory.h>`),
 * which in turn derives from `NandFlashMemory`. It implements the W25N command protocol over Quad-SPI
 * (2-step software reset, JEDEC ID read, page array-to-cache transfer, status register polling, and
 * Quad Output Fast Read for main/spare page data).
 *
 * Concrete chip variants such as `W25N04KWZEIR` inherit from `W25N` and supply chip-specific geometry
 * and JEDEC ID constants.
 *
 * @code
 * // Example from bootloader/App/src/bsp.cpp using W25N04KWZEIR (derived from W25N)
 * W25N04KWZEIR nand;
 *
 * gpioD.setAsOutput(0);
 * W25N04KWZEIR::config_t nandConfig = {
 *     qspi0,
 *     {&gpioD, 0}
 * };
 *
 * error_t result = nand.initialize(nandConfig);
 * @endcode
 */
class W25N : public QuadspiNandFlashMemory
{
public:
	/**
	 * @brief Constructs a W25N driver instance.
	 *
	 * @param None.
	 * @return None (Constructor).
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning The QSPI peripheral and chip-select pin must be bound via `initialize()` before calling any flash operations.
	 * @note Base class constructors initialize `mDev` and internal NAND buffers to null/zero states.
	 * @pre None.
	 * @post The `W25N` object is constructed in an uninitialized state.
	 * @deprecated None.
	 */
	W25N();

	/**
	 * @brief Resets the W25N NAND flash device using the 2-step Enable Reset (0x66) and Reset Device (0x99) sequence.
	 *
	 * @param None.
	 * @return error_t Returns `ERROR_NONE` on success, or a QSPI transmission error code on failure.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning Blocks the calling thread for 1 ms (`thread::delay(1)`) after issuing the reset sequence to satisfy the tRST recovery time.
	 * @note Overrides `NandFlashMemory::reset()` to issue the Winbond W25N software reset sequence over 1-wire SPI.
	 * @pre `mDev` and `mCsPin` must be configured via `QuadspiNandFlashMemory::initialize()`.
	 * @post The W25N device is reset and ready to accept subsequent commands.
	 * @deprecated None.
	 */
	error_t reset(void) override;

	/**
	 * @brief Reads the 24-bit JEDEC manufacturer and device ID from the W25N flash chip.
	 *
	 * @param[out] des Reference to a 32-bit variable receiving the 24-bit JEDEC ID (e.g., `0xEFBA23`).
	 * @return error_t Returns `ERROR_NONE` on success, or a QSPI transfer error code on failure.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning Acquires and releases the QSPI bus mutex (`mDev->lock()` / `mDev->unlock()`).
	 * @note Overrides `NandFlashMemory::readJedecId()` using the W25N `0x9F` (READ_JEDEC_ID) instruction with 1 dummy byte.
	 * @pre `mDev` and `mCsPin` must be configured via `QuadspiNandFlashMemory::initialize()`.
	 * @post `des` contains the 24-bit JEDEC ID (`(MFR << 16) | DEV_ID`) on success.
	 * @deprecated None.
	 */
	error_t readJedecId(uint32_t &des) override;

	/**
	 * @brief Reads the main data area of the specified NAND page into the destination buffer.
	 *
	 * @param[in] block Zero-based target block index.
	 * @param[in] page Zero-based page index within the target block.
	 * @param[out] des Pointer to the destination buffer of at least `mPageSize` bytes.
	 * @return error_t Returns `ERROR_NONE` on success, `TIMEOUT` if the flash stays busy beyond 10 ms, or a QSPI error code.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning `des` must point to a writable buffer of at least `mPageSize` bytes.
	 * @note Overrides `NandFlashMemory::readPageData()` by issuing `PAGE_DATA_READ (0x13)`, polling SR3 BUSY, and reading via `FAST_READ_QUAD_OUTPUT (0x6B)` from column 0.
	 * @pre The W25N device has been initialized via `initialize()`.
	 * @post `des` contains `mPageSize` bytes read from `(block, page)` on success.
	 * @deprecated None.
	 */
	error_t readPageData(uint32_t block, uint16_t page, uint8_t *des) override;

	/**
	 * @brief Reads the spare (OOB) area of the specified NAND page into the destination buffer.
	 *
	 * @param[in] block Zero-based target block index.
	 * @param[in] page Zero-based page index within the target block.
	 * @param[out] des Pointer to the destination buffer receiving the spare area bytes.
	 * @return error_t Returns `ERROR_NONE` on success, `TIMEOUT` if the flash stays busy beyond 10 ms, or a QSPI error code.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning Ensure `des` is large enough for the read transfer (see implementation `@bug` note regarding read length).
	 * @note Overrides `NandFlashMemory::readPageSpare()` by loading `(block, page)` into the on-chip cache and reading from column offset `mPageSize`.
	 * @pre The W25N device has been reset and `mPageSize` has been initialized.
	 * @post `des` contains the spare area bytes of `(block, page)` on success.
	 * @deprecated None.
	 */
	error_t readPageSpare(uint32_t block, uint16_t page, uint8_t *des) override;

protected :
	/**
	 * @brief Winbond W25N SPI/QSPI instruction opcode enumeration.
	 */
	enum cmd_t : uint8_t
	{
		// Reset Operations
		DEVICE_RESET = 0xFF,					///< Device Reset instruction
		ENABLE_RESET = 0x66,					///< Enable Reset instruction
		RESET_DEVICE = 0x99,					///< Reset Device instruction

		// Identification
		READ_JEDEC_ID = 0x9F,					///< Read JEDEC ID (Manufacturer ID: 0xEF, Device ID: 0xBA23)

		// Status / Feature Register Operations
		READ_STATUS_REGISTER = 0x0F,			///< Read Status / Feature Register (also accepts 0x05)
		WRITE_STATUS_REGISTER = 0x1F,			///< Write Status / Feature Register (also accepts 0x01)
		WRITE_ENABLE = 0x06,					///< Write Enable instruction
		WRITE_DISABLE = 0x04,					///< Write Disable instruction

		// Erase Operations
		BLOCK_ERASE = 0xD8,						///< 128KB Block Erase instruction

		// Program Operations
		LOAD_PROGRAM_DATA = 0x02,				///< Program Data Load (resets buffer to 0xFF)
		RANDOM_LOAD_PROGRAM_DATA = 0x84,		///< Random Program Data Load
		QUAD_LOAD_PROGRAM_DATA = 0x32,			///< Quad Program Data Load (resets buffer to 0xFF)
		QUAD_RANDOM_LOAD_PROGRAM_DATA = 0x34,	///< Quad Random Program Data Load
		PROGRAM_EXECUTE = 0x10,					///< Program Execute (commits buffer to flash array)

		// Read Operations
		PAGE_DATA_READ = 0x13,					///< Page Data Read (transfers page from array to cache buffer)
		READ_DATA = 0x03,						///< Read Data from buffer (up to 54MHz)
		FAST_READ = 0x0B,						///< Fast Read from buffer (up to 104MHz)
		FAST_READ_4BYTE = 0x0C,					///< Fast Read with 4-Byte Address
		FAST_READ_DUAL_OUTPUT = 0x3B,			///< Fast Read Dual Output
		FAST_READ_DUAL_OUTPUT_4BYTE = 0x3C,		///< Fast Read Dual Output with 4-Byte Address
		FAST_READ_QUAD_OUTPUT = 0x6B,			///< Fast Read Quad Output
		FAST_READ_QUAD_OUTPUT_4BYTE = 0x6C,		///< Fast Read Quad Output with 4-Byte Address
		FAST_READ_DUAL_IO = 0xBB,				///< Fast Read Dual I/O
		FAST_READ_DUAL_IO_4BYTE = 0xBC,			///< Fast Read Dual I/O with 4-Byte Address
		FAST_READ_QUAD_IO = 0xEB,				///< Fast Read Quad I/O
		FAST_READ_QUAD_IO_4BYTE = 0xEC,			///< Fast Read Quad I/O with 4-Byte Address

		// Power Management
		DEEP_POWER_DOWN = 0xB9,					///< Deep Power-Down instruction
		RELEASE_POWER_DOWN = 0xAB				///< Release Power-Down instruction
	};

	/**
	 * @brief Winbond W25N status/feature register address enumeration.
	 */
	enum srAddr_t : uint8_t
	{
		SR1_PROTECTION = 0xA0,	///< Protection Register
		SR2_CONFIG     = 0xB0,	///< Configuration Register
		SR3_STATUS     = 0xC0	///< Status Register (BUSY, WEL, E-FAIL, P-FAIL, ECC)
	};

	/**
	 * @brief Bit masks for Status Register 3 (`SR3_STATUS`).
	 */
	enum sr3Bit_t : uint8_t
	{
		SR3_BUSY_MSK   = (1 << 0),	///< Operation in progress (1 = Busy, 0 = Ready)
		SR3_WEL_MSK    = (1 << 1),	///< Write Enable Latch
		SR3_EFAIL_MSK  = (1 << 2),	///< Erase Failure
		SR3_PFAIL_MSK  = (1 << 3),	///< Program Failure
		SR3_ECC_MSK    = (3 << 4)	///< ECC Status bits [5:4]
	};

	static const Quadspi::specification_t mSpec;          ///< QSPI bus timing and clock mode specification for W25N.
	static const Quadspi::dataform_t mControlByteForm;    ///< 1-wire 8-bit full-duplex data format for single-byte commands.
	static const Quadspi::dataform_t mControlWordForm;    ///< 1-wire 32-bit full-duplex data format for 4-byte command+address frames.
	static const Quadspi::dataform_t mDataReceiveByteForm;///< 4-wire (Quad) 8-bit read-only data format for bulk data reception.

	/**
	 * @brief Issues the `PAGE_DATA_READ (0x13)` command to load a NAND page from the array into the on-chip cache buffer.
	 *
	 * @param[in] block Zero-based target block index.
	 * @param[in] page Zero-based page index within the target block.
	 * @return error_t Returns `ERROR_NONE` on success, or a QSPI transfer error code on failure.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning Caller must poll `waitUntilReady()` after this call before reading data from the on-chip cache.
	 * @note Encodes `(block, page)` into the 24-bit page address field following the `0x13` opcode.
	 * @pre `mDev` and `mCsPin` must be configured.
	 * @post The W25N chip begins transferring the addressed page into its internal data buffer.
	 * @deprecated None.
	 */
	error_t transmitPageDataRead(uint32_t block, uint32_t page);
	
	/**
	 * @brief Reads `count` bytes from the W25N on-chip page buffer starting at `column` using `FAST_READ_QUAD_OUTPUT (0x6B)`.
	 *
	 * @param[in] column Starting byte offset (column address) within the on-chip page buffer.
	 * @param[out] des Pointer to the destination buffer receiving the read bytes.
	 * @param[in] count Number of bytes to read in Quad Output mode.
	 * @return error_t Returns `ERROR_NONE` on success, or a QSPI transfer error code on failure.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning `des` must point to a buffer of at least `count` bytes.
	 * @note Sends the 32-bit `[0x6B, col_hi, col_lo, dummy]` header over 1-wire SPI, then receives `count` bytes over 4-wire Quad SPI.
	 * @pre Target page has been loaded into the W25N on-chip cache via `transmitPageDataRead()` and `waitUntilReady()`.
	 * @post `des` holds `count` bytes read from the on-chip buffer starting at `column`.
	 * @deprecated None.
	 */
	error_t transmitFastReadQuadOutput(uint32_t column, uint8_t *des, uint32_t count);

	/**
	 * @brief Reads a single status/feature register (`SR1`, `SR2`, or `SR3`) from the W25N device.
	 *
	 * @param[in] regAddr Status register address (`srAddr_t`, e.g., `SR3_STATUS`).
	 * @param[out] des Reference to a byte variable receiving the status register value.
	 * @return error_t Returns `ERROR_NONE` on success, or a QSPI transfer error code on failure.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning Acquires and releases the QSPI bus mutex (`mDev->lock()` / `mDev->unlock()`).
	 * @note Uses opcode `READ_STATUS_REGISTER (0x0F)` in a 32-bit transfer frame.
	 * @pre `mDev` and `mCsPin` must be configured.
	 * @post `des` contains the value of status register `regAddr` on success.
	 * @deprecated None.
	 */
	error_t readStatusRegister(uint8_t regAddr, uint8_t &des);

	/**
	 * @brief Polls Status Register 3 (`SR3_STATUS`) until the `SR3_BUSY_MSK` bit clears or a timeout occurs.
	 *
	 * @param[in] timeoutMs Maximum wait duration in milliseconds.
	 * @return error_t Returns `ERROR_NONE` when ready, `TIMEOUT` if the deadline expires, or a QSPI error code.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning Yields the calling thread (`thread::yield()`) on each polling iteration.
	 * @note Uses `util/Timeout` to track elapsed time.
	 * @pre `mDev` and `mCsPin` must be configured.
	 * @post The W25N device is no longer busy when `ERROR_NONE` is returned.
	 * @deprecated None.
	 */
	error_t waitUntilReady(uint32_t timeoutMs);

private :

};


#endif
