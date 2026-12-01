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
 * @brief Early Core 0 / Core 1 system initialization routines for the J-Link debug helper project.
 */

/**
 * @details Empty board initialization placeholder; JTAG and LED setup are performed directly in
 *          `initializeSystem()` on Core 0.
 * @see initializeSystem()
 * @todo None.
 * @bug None.
 */
void initializeBoard()
{

}

/**
 * @details Core 0 early system entry that disables IRQs, enables GPIO Port G and Port N clocks,
 *          configures `PG11`..`PG15` multi-function pins (`SYS->GPG_MFPH`) to alternate function 3
 *          for JTAG/J-Link attachment, configures `PN6` (Red LED) as an active-low output and turns
 *          it on to indicate J-Link readiness, and then loops on `__NOP()` indefinitely.
 * @see initializeSystem1()
 * @todo None.
 * @bug None.
 */
void initializeSystem()
{
    // Disable interrupts while parking Core 0 for J-Link attachment
    __disable_irq();

    // Enable GPIO Port G (JTAG pins) and Port N (status LED) clocks
    CLK->SYSCLK1 |= CLK_SYSCLK1_GPGCKEN_Msk | CLK_SYSCLK1_GPNCKEN_Msk;

    // Route PG11..PG15 to JTAG alternate function (MFP = 0x3) for J-Link connection
    SYS->GPG_MFPH = (SYS->GPG_MFPH & ~0xFFFFF000UL) | 0x33333000UL;

    // Configure PN6 (Red LED) as push-pull output and turn it on (active-low)
    PN->MODE = (PN->MODE & ~(0x3UL << 12)) | (0x1UL << 12);
    PN->DOUT &= ~(1UL << 6);

    // Hold Core 0 in an idle NOP loop so a debugger can attach cleanly
	while (1)
    {
        __NOP();
	}
}

/**
 * @details Core 1 early system entry that disables IRQs, clears the secondary-core warm-boot address
 *          register (`SYS->CA35WRBADR1`), and polls it until a non-zero jump address is written by
 *          the debugger or Core 0, at which point Core 1 branches to that reset entry point.
 * @see initializeSystem()
 * @todo None.
 * @bug None.
 */
void initializeSystem1()
{
    // Disable interrupts and clear the Core 1 warm-boot jump address register
    __disable_irq();
    SYS->CA35WRBADR1 = 0;

    // Poll CA35WRBADR1 until a non-zero target reset address is written, then jump to it
    while (1)
    {
        uintptr_t bootAddr = SYS->CA35WRBADR1;
        if (bootAddr != 0)
        {
            void (*jumpToReset)(void) = (void (*)(void))bootAddr;
            jumpToReset();
        }
        __NOP();
    }
}
