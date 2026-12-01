/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#ifndef DEV_LED__H_
#define DEV_LED__H_

/**
 * @file led.h
 * @brief On-board status LED control interface for the NuMaker-HMI-MA35H0-A1 board.
 */

/**
 * @namespace led
 * @brief Provides initialization and on/off control for the Red, Green, and Yellow board LEDs.
 */
namespace led
{
	/**
	 * @brief Initializes the GPIO pins connected to the Red, Green, and Yellow LEDs and turns them off.
	 *
	 * @param None.
	 * @return None.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning Ensure the `gpioN` peripheral clock is enabled before calling this function.
	 * @note Configures `PN6` (Red), `PN7` (Green), and `PN10` (Yellow) as push-pull outputs.
	 * @pre yss OS GPIO subsystem is ready.
	 * @post All three LED GPIO pins are configured as outputs and driven to the off state (logic High).
	 * @deprecated None.
	 */
	void initialize();

	/**
	 * @brief Turns the Red LED on or off.
	 *
	 * @param[in] on Set to `true` to turn the Red LED on, or `false` to turn it off.
	 * @return None.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning None.
	 * @note The on-board LED is active-low (`gpioN.setOutput(6, !on)`).
	 * @pre `led::initialize()` must have been called.
	 * @post `PN6` output level reflects the requested Red LED state.
	 * @deprecated None.
	 */
	void setRed(bool on);

	/**
	 * @brief Turns the Green LED on or off.
	 *
	 * @param[in] on Set to `true` to turn the Green LED on, or `false` to turn it off.
	 * @return None.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning None.
	 * @note The on-board LED is active-low (`gpioN.setOutput(7, !on)`).
	 * @pre `led::initialize()` must have been called.
	 * @post `PN7` output level reflects the requested Green LED state.
	 * @deprecated None.
	 */
	void setGreen(bool on);

	/**
	 * @brief Turns the Yellow LED on or off.
	 *
	 * @param[in] on Set to `true` to turn the Yellow LED on, or `false` to turn it off.
	 * @return None.
	 * @author Yoon-Ki Hong
	 * @date 2026-12-02
	 * @warning None.
	 * @note The on-board LED is active-low (`gpioN.setOutput(10, !on)`).
	 * @pre `led::initialize()` must have been called.
	 * @post `PN10` output level reflects the requested Yellow LED state.
	 * @deprecated None.
	 */
	void setYellow(bool on);
}

#endif

