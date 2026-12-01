#include "led.h"
#include <yss/instance.h>

/**
 * @file dev_led.cpp
 * @brief Implementation of on-board status LED control functions for NuMaker-HMI-MA35H0-A1.
 */

namespace led
{
	/**
	 * @details Configures `PN6` (Red), `PN7` (Green), and `PN10` (Yellow) on `gpioN` as digital outputs
	 *          and initializes all three LEDs to the off state.
	 * @see led::setRed()
	 * @see led::setGreen()
	 * @see led::setYellow()
	 * @todo None.
	 * @bug None.
	 */
	void initialize()
	{
		// Configure GPIO Port N pins for the three on-board status LEDs
		gpioN.setAsOutput(6);  // Red LED (PN6)
		gpioN.setAsOutput(7);  // Green LED (PN7)
		gpioN.setAsOutput(10); // Yellow LED (PN10)

		// Turn all LEDs off initially
		setRed(false);
		setGreen(false);
		setYellow(false);
	}

	/**
	 * @details Drives `PN6` low when `on` is `true` and high when `on` is `false` (active-low LED circuit).
	 * @see led::initialize()
	 * @todo None.
	 * @bug None.
	 */
	void setRed(bool on)
	{
		// Active-low output for Red LED on PN6
		gpioN.setOutput(6, !on);
	}

	/**
	 * @details Drives `PN7` low when `on` is `true` and high when `on` is `false` (active-low LED circuit).
	 * @see led::initialize()
	 * @todo None.
	 * @bug None.
	 */
	void setGreen(bool on)
	{
		// Active-low output for Green LED on PN7
		gpioN.setOutput(7, !on);
	}

	/**
	 * @details Drives `PN10` low when `on` is `true` and high when `on` is `false` (active-low LED circuit).
	 * @see led::initialize()
	 * @todo None.
	 * @bug None.
	 */
	void setYellow(bool on)
	{
		// Active-low output for Yellow LED on PN10
		gpioN.setOutput(10, !on);
	}
}