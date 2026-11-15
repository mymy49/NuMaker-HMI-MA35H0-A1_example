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
#include <string.h>

void thread_blinkGreen();

void thread_handleUartMsg();

void printClockConfig();

int main(void) 
{
	char str[256];
	uint32_t len;

	initializeYss();

	initializeBoard();

	thread::add(thread_blinkGreen, 4 * 1024);
	thread::add(thread_handleUartMsg, 4 * 1024);
	
	sprintf(str, "\n\rStarts yss OS Bootloader\n");
	len = strlen(str);
	msg.lock();
	msg.push(str, len);
	msg.unlock();

	printClockConfig();

    while (1)
    {
		thread::yield();
    }
}

void pushMsg(char *str)
{
	uint32_t len;
	len = strlen(str);

	msg.lock();
	msg.push(str, len);
	msg.unlock();
}

void printClockConfig()
{
	char str[256];

	sprintf(str, "\n\r##### Clock Configuration #####");
	pushMsg(str);

	sprintf(str, "\n\r- HXT\t\t: %7u kHz", clock.getHxtFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- CAPLL\t\t: %7u kHz", clock.getCapllClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- DDRPLL\t: %7u kHz", clock.getDdrpllClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- SYSPLL\t: %7u kHz", clock.getSyspllClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- EPLL\t\t: %7u kHz", clock.getEpllClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- CACLK\t\t: %7u kHz", clock.getCaClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- SYSCLK0\t: %7u kHz", clock.getSysclk0ClockFrequency() / 1000);
	pushMsg(str);

	sprintf(str, "\n\r- SYSCLK1\t: %7u kHz", clock.getSysclk1ClockFrequency() / 1000);
	pushMsg(str);
}

void thread_blinkGreen()
{
	while(1)
	{
		led::setGreen(true);
		thread::delay(50);

		led::setGreen(false);
		thread::delay(50);
	}
}

void thread_handleUartMsg()
{
	uint8_t *buf;
	uint32_t len;

	while(1)
	{
		msg.lock();
		len = msg.getStoredBufferSize();

		if(len > 0)
		{
			buf = msg.getStoredBuffer();
			uart0.lock();	
			uart0.send(buf, len);
			uart0.unlock();
			msg.releaseStoredBuffer(len);
		}
		msg.unlock();

		thread::yield();
	}
}