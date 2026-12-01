/*
 * Copyright (c) 2015 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

/**
 * @file config.h
 * @brief yss OS compile-time configuration header for the NuMaker-HMI-MA35H0-A1 bootloader.
 */

#ifndef YSS_CONFIG__H_
#define YSS_CONFIG__H_

// ####################### External Crystal Clock Frequency #######################
// If HXT_CLOCK_FREQ is defined, PLL setup uses the external crystal (HSE/HXT) as source.
// Otherwise, PLL setup uses the internal oscillator (HSI/HIRC) as source.
// The crystal frequency must be a multiple of 4 MHz.
//#define HXT_CLOCK_FREQ 24000000

// ####################### Scheduler Configuration #######################
/// Hardware timer assigned to the yss OS runtime clock (`RUNTIME_TIMER0`..`3`).
#define YSS_RUNTIME_TIMER	RUNTIME_TIMER0

/// Hardware timer assigned to the yss OS delay subsystem.
#define YSS_DELAY_TIMER		RUNTIME_TIMER1

/// Number of SysTick clock cycles allotted per thread time slice.
#define THREAD_GIVEN_CLOCK	1000000

/// Maximum number of concurrent threads supported by the scheduler.
#define MAX_THREAD			16

/// Fill newly allocated thread stacks with the 0xAA watermark pattern (`true` / `false`).
#define FILL_THREAD_STACK	false

// ####################### GUI Configuration #######################
/// Enable or disable the built-in yss OS GUI library (`true` / `false`).
#define USE_GUI				false

// ####################### KEY Configuration #######################
/// Maximum number of software key instances (0 disables key handling).
#define NUM_OF_YSS_KEY		0

// ###################### Peripheral Activation ######################
// Change `false` to `true` to instantiate and enable the corresponding peripheral driver.

// BPWM activation
#define BPWM0_ENABLE		false   ///< Enable BPWM0 peripheral instance.
#define BPWM1_ENABLE		false   ///< Enable BPWM1 peripheral instance.

// CRC activation
#define CRC_ENABLE			true    ///< Enable CRC peripheral instance.

// EADC activation
#define EADC_ENABLE			false   ///< Enable EADC peripheral instance.

// EMAC activation
#define EMAC0_ENABLE		true    ///< Enable EMAC0 peripheral instance.

// I2C activation
#define I2C0_ENABLE			false   ///< Enable I2C0 peripheral instance.
#define I2C1_ENABLE			false   ///< Enable I2C1 peripheral instance.

// I2S activation
#define I2S0_ENABLE			false   ///< Enable I2S0 peripheral instance.

// PWM activation
#define PWM0_ENABLE			false   ///< Enable PWM0 peripheral instance.
#define PWM1_ENABLE			false   ///< Enable PWM1 peripheral instance.
#define PWM2_ENABLE			false   ///< Enable PWM2 peripheral instance.
#define PWM3_ENABLE			false   ///< Enable PWM3 peripheral instance.

// QSPI activation
#define	QSPI0_ENABLE		true    ///< Enable QSPI0 peripheral instance (connected to W25N04KWZEIR).
#define	QSPI1_ENABLE		false   ///< Enable QSPI1 peripheral instance.

// SPI activation
#define SPI0_ENABLE			false   ///< Enable SPI0 peripheral instance.

// TIMER activation
#define TIMER0_ENABLE		false   ///< Enable TIMER0 peripheral instance.
#define TIMER1_ENABLE		false   ///< Enable TIMER1 peripheral instance.
#define TIMER2_ENABLE		false   ///< Enable TIMER2 peripheral instance.
#define TIMER3_ENABLE		false   ///< Enable TIMER3 peripheral instance.

// UART activation
#define UART0_ENABLE		true    ///< Enable UART0 peripheral instance (debug/boot console).
#define UART1_ENABLE		false   ///< Enable UART1 peripheral instance.
#define UART2_ENABLE		false   ///< Enable UART2 peripheral instance.

// USCI activation
#define USPI0_ENABLE		false   ///< Enable USCI SPI0 peripheral instance.
#define UUART0_ENABLE		false   ///< Enable USCI UART0 peripheral instance.

#endif

