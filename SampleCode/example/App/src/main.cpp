/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#include <stdio.h>
#include <yss.h>
#include <bsp.h>
#include <util/runtime.h>

/**
 * @file main.cpp
 * @brief Multi-threaded LED blink sample application for NuMaker-HMI-MA35H0-A1 running yss OS.
 */

/// Worker thread toggling the Red LED every 500 ms (1 Hz).
void thread_blinkRed();

/// Worker thread toggling the Green LED every 250 ms (2 Hz).
void thread_blinkGreen();

/// Worker thread toggling the Yellow LED every 125 ms (4 Hz).
void thread_blinkYellow();

/**
 * @details Initializes the yss OS kernel (`initializeYss()`) and board LEDs (`initializeBoard()`),
 *          spawns three independent 4 KB-stack worker threads to blink the Red, Green, and Yellow
 *          LEDs at different frequencies, and yields execution in an infinite loop.
 * @see initializeBoard()
 * @see thread_blinkRed()
 * @see thread_blinkGreen()
 * @see thread_blinkYellow()
 * @todo None.
 * @bug None.
 */
int main(void) 
{
	// Initialize yss OS kernel, clocks, and scheduler
	initializeYss();

	// Initialize on-board LED GPIOs
	initializeBoard();

	// Spawn three independent threads for Red, Green, and Yellow LED blinking
	thread::add(thread_blinkRed, 4 * 1024);
	thread::add(thread_blinkGreen, 4 * 1024);
	thread::add(thread_blinkYellow, 4 * 1024);

	// Idle loop yielding CPU time to worker threads
    while (1)
    {
		thread::yield();
    }
}

/**
 * @details Continuously toggles the Red LED on for 500 ms and off for 500 ms using `thread::delay()`.
 * @see led::setRed()
 * @todo None.
 * @bug None.
 */
void thread_blinkRed()
{
	while(1)
	{
		// Turn Red LED on for 500 ms
		led::setRed(true);
		thread::delay(500);

		// Turn Red LED off for 500 ms
		led::setRed(false);
		thread::delay(500);
	}
}

/**
 * @details Continuously toggles the Green LED on for 250 ms and off for 250 ms using `thread::delay()`.
 * @see led::setGreen()
 * @todo None.
 * @bug None.
 */
void thread_blinkGreen()
{
	while(1)
	{
		// Turn Green LED on for 250 ms
		led::setGreen(true);
		thread::delay(250);

		// Turn Green LED off for 250 ms
		led::setGreen(false);
		thread::delay(250);
	}
}

/**
 * @details Continuously toggles the Yellow LED on for 125 ms and off for 125 ms using `thread::delay()`.
 * @see led::setYellow()
 * @todo None.
 * @bug None.
 */
void thread_blinkYellow()
{
	while(1)
	{
		// Turn Yellow LED on for 125 ms
		led::setYellow(true);
		thread::delay(125);

		// Turn Yellow LED off for 125 ms
		led::setYellow(false);
		thread::delay(125);
	}
}


