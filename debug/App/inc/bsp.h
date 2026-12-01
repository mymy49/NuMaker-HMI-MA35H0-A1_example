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
 * @brief Board Support Package (BSP) declarations for the J-Link debug helper project.
 */

/**
 * @brief Board-level initialization hook for the debug helper project.
 *
 * @param None.
 * @return None.
 * @author Yoon-Ki Hong
 * @date 2026-12-02
 * @warning In this debug helper project, hardware setup for JTAG/LED occurs in `initializeSystem()` before `main()`.
 * @note Left intentionally empty as a placeholder hook.
 * @pre None.
 * @post No peripheral state is modified.
 * @deprecated None.
 */
void initializeBoard(void);

#endif
