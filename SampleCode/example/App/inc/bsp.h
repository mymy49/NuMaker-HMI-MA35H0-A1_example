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

/**
 * @file bsp.h
 * @brief Board Support Package (BSP) declarations for the LED-blink sample application.
 */

/**
 * @brief Initializes the board peripherals required by the sample application (on-board LEDs).
 *
 * @param None.
 * @return None.
 * @author Yoon-Ki Hong
 * @date 2026-12-02
 * @warning Must be called after `initializeYss()` so GPIO clocks and drivers are active.
 * @note Calls `led::initialize()` to configure the Red, Green, and Yellow LED GPIO pins.
 * @pre `initializeYss()` has completed successfully.
 * @post On-board status LEDs are configured as outputs and turned off.
 * @deprecated None.
 */
void initializeBoard(void);

#endif
