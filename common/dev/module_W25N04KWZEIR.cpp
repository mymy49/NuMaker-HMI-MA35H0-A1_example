/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#include "W25N04KWZEIR.h"
#include <yss/scheduler.h>

/**
 * @file module_W25N04KWZEIR.cpp
 * @brief Implementation of the Winbond W25N04KWZEIR 4Gb QSPI NAND flash device parameters.
 */

/**
 * @details Default constructor; inherits all QSPI protocol operations from `W25N`.
 * @see W25N::W25N()
 * @todo None.
 * @bug None.
 */
W25N04KWZEIR::W25N04KWZEIR()
{

}

/**
 * @details Returns the Winbond W25N04KWZEIR JEDEC ID (`0xEF` Winbond Manufacturer ID + `0xBA23` Device ID).
 * @see W25N::readJedecId()
 * @todo None.
 * @bug None.
 */
uint32_t W25N04KWZEIR::getJedecId()
{
	// Winbond (0xEF) W25N04KWZEIR (0xBA23)
	return 0xEFBA23;
}

/**
 * @details Returns the fixed number of pages per block (64) defined in the W25N04KWZEIR datasheet.
 * @see NandFlashMemory::getCapacity()
 * @todo None.
 * @bug None.
 */
uint32_t W25N04KWZEIR::getPageCount()
{
	// 64 pages per 128 KB erase block
	return 64;
}

/**
 * @details Returns the fixed total number of erase blocks (4096) in the 4Gb (512 MB) W25N04KWZEIR array.
 * @see NandFlashMemory::getCapacity()
 * @todo None.
 * @bug None.
 */
uint32_t W25N04KWZEIR::getBlockCount()
{
	// 4096 blocks * 128 KB = 512 MB (4 Gb)
	return 4096;
}

/**
 * @details Returns the fixed main data area size per page (2048 bytes) for the W25N04KWZEIR.
 * @see NandFlashMemory::initializeNandFlashMemory()
 * @todo None.
 * @bug None.
 */
uint32_t W25N04KWZEIR::getPageSize()
{
	// 2048 bytes main data area per page
	return 2048;
}

/**
 * @details Returns the fixed spare (OOB) area size per page (128 bytes) for the W25N04KWZEIR.
 * @see NandFlashMemory::initializeNandFlashMemory()
 * @todo None.
 * @bug None.
 */
uint32_t W25N04KWZEIR::getSpareSize()
{
	// 128 bytes spare (OOB/ECC) area per page
	return 128;
}

