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
 * @brief Board Support Package (BSP) implementation for the LED-blink sample application.
 */

/**
 * @details Initializes the on-board Red, Green, and Yellow LED GPIO pins via `led::initialize()`.
 * @see led::initialize()
 * @todo None.
 * @bug None.
 */
void initializeBoard(void)
{
	// Initialize on-board status LEDs (Red, Green, Yellow)
	led::initialize();
}
