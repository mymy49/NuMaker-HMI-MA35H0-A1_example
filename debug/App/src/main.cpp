/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

/**
 * @file main.cpp
 * @brief Minimal entry point for the NuMaker-HMI-MA35H0-A1 J-Link debug helper project.
 */

/**
 * @details Fallback infinite loop; under normal startup of this debug helper image, execution halts
 *          earlier inside `initializeSystem()` after enabling JTAG pins and turning on the Red LED.
 * @see initializeSystem()
 * @todo None.
 * @bug None.
 */
int main(void) 
{
    // Idle indefinitely if execution ever reaches main()
    while (1)
    {

    }
}

