/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#ifndef YSS_MOD_QSFLASH_N25QXXX__H_
#define YSS_MOD_QSFLASH_N25QXXX__H_

#include "W25N.h"

/**
 * @file W25N04KWZEIR.h
 * @brief Concrete driver header file for the Winbond W25N04KWZEIR 4Gb (512 MB) QSPI NAND flash memory.
 */

/**
 * @class W25N04KWZEIR
 * @brief Concrete device driver for the Winbond W25N04KWZEIR 4Gb (512 MB) QSPI NAND flash chip.
 *
 * @details
 * This class inherits from `W25N` (defined in `common/dev/W25N.h`, which derives from
 * `QuadspiNandFlashMemory` and `NandFlashMemory` in the `yss` submodule). It specializes the
 * pure virtual geometry and identification getters for the W25N04KWZEIR device:
 * - JEDEC ID: `0xEFBA23`
 * - Blocks: 4096
 * - Pages per block: 64
 * - Main page size: 2048 bytes
 * - Spare (OOB) area size: 128 bytes
 *
 * @code
 * // Example from bootloader/App/src/bsp.cpp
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
class W25N04KWZEIR : public W25N
{
public:
	/**
	 * @brief Constructs a W25N04KWZEIR driver instance.
	 *
	 * @param None.
	 * @return None (Constructor).
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning Must be initialized via `QuadspiNandFlashMemory::initialize()` before use.
	 * @note Delegates base state initialization to `W25N`.
	 * @pre None.
	 * @post The `W25N04KWZEIR` instance is created in an uninitialized state.
	 * @deprecated None.
	 */
	W25N04KWZEIR();

	/**
	 * @brief Returns the number of pages per erase block for the W25N04KWZEIR (64 pages).
	 *
	 * @param None.
	 * @return uint32_t Number of pages per block (`64`).
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning None.
	 * @note Overrides `NandFlashMemory::getPageCount()` with the W25N04KWZEIR hardware geometry.
	 * @pre None.
	 * @post The internal state of the object remains unchanged.
	 * @deprecated None.
	 */
	uint32_t getPageCount() override;

	/**
	 * @brief Returns the total number of erase blocks in the W25N04KWZEIR (4096 blocks).
	 *
	 * @param None.
	 * @return uint32_t Total block count (`4096`).
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning None.
	 * @note Overrides `NandFlashMemory::getBlockCount()` with the W25N04KWZEIR hardware geometry.
	 * @pre None.
	 * @post The internal state of the object remains unchanged.
	 * @deprecated None.
	 */
	uint32_t getBlockCount() override;

	/**
	 * @brief Returns the main data area size of a single page for the W25N04KWZEIR (2048 bytes).
	 *
	 * @param None.
	 * @return uint32_t Main page size in bytes (`2048`).
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning None.
	 * @note Overrides `NandFlashMemory::getPageSize()` with the W25N04KWZEIR hardware geometry.
	 * @pre None.
	 * @post The internal state of the object remains unchanged.
	 * @deprecated None.
	 */
	uint32_t getPageSize() override;

	/**
	 * @brief Returns the spare (OOB) area size per page for the W25N04KWZEIR (128 bytes).
	 *
	 * @param None.
	 * @return uint32_t Spare area size in bytes (`128`).
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning None.
	 * @note Overrides `NandFlashMemory::getSpareSize()` with the W25N04KWZEIR hardware geometry.
	 * @pre None.
	 * @post The internal state of the object remains unchanged.
	 * @deprecated None.
	 */
	uint32_t getSpareSize() override;

	/**
	 * @brief Returns the expected 24-bit JEDEC ID of the W25N04KWZEIR (`0xEFBA23`).
	 *
	 * @param None.
	 * @return uint32_t Expected JEDEC ID (`0xEFBA23`: Manufacturer `0xEF`, Device `0xBA23`).
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning None.
	 * @note Overrides `NandFlashMemory::getJedecId()` for verification during `initializeNandFlashMemory()`.
	 * @pre None.
	 * @post The internal state of the object remains unchanged.
	 * @deprecated None.
	 */
	uint32_t getJedecId() override;

protected :



private :
};

#endif
