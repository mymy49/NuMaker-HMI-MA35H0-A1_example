/*
 * Copyright (c) 2026 Yoon-Ki Hong
 *
 * This file is subject to the terms and conditions of the MIT License.
 * See the file "LICENSE" in the main directory of this archive for more details.
 */

#include <bsp.h>
#include <yss/instance.h>
#include <yss/debug.h>

Fifo msg(8 * 1024);

void initializeBoard(void)
{
	led::initialize();

	// UART0
	gpioE.lock();
	gpioE.setAsAltFunc(14, Gpio::PE14_UART0_TXD);
	gpioE.setAsAltFunc(15, Gpio::PE15_UART0_RXD);
	gpioE.unlock();
	
	Uart::config_t uart0Config =
	{
		Uart::MODE_NORMAL,		//mode_t mode;			// 동작 모드의 종류를 설정합니다.
		115200,					//uint32_t baudrate;	// 보레이트를 설정합니다.
		Uart::STOP_1BIT,		//stopbit_t stopbit;	// Stop Bit의 종류를 설정합니다.
		Uart::PARITY_NONE,		//parityBit_t parity;	// 패리티 비트를 설정합니다.
		false,					//bool hwfc;
		nullptr,				//void *rcvBuf;			// 수신 버퍼를 설정합니다.
		64,						//uint32_t rcvBufSize;	// 수신 버퍼의 크기를 설정합니다.
	};
	
	uart0.lock();
	uart0.enableClock();
	uart0.reset();
	uart0.initialize(uart0Config);
	uart0.enableInterrupt();
	uart0.unlock();

	// QSPI0
	gpioD.lock();
	gpioD.setAsAltFunc(0, Gpio::PD0_QSPI0_SS0);
	gpioD.setAsAltFunc(1, Gpio::PD1_QSPI0_CLK);
	gpioD.setAsAltFunc(2, Gpio::PD2_QSPI0_MOSI0);
	gpioD.setAsAltFunc(3, Gpio::PD3_QSPI0_MISO0);
	gpioD.setAsAltFunc(4, Gpio::PD4_QSPI0_MOSI1);
	gpioD.setAsAltFunc(5, Gpio::PD5_QSPI0_MISO1);
	gpioD.unlock();

	Quadspi::config_t qspi0Config = 
	{
		Quadspi::MODE_MAIN
	};

	qspi0.enableClock();
	qspi0.initialize(qspi0Config);
	qspi0.enableInterrupt();
}

void initializeMultiCore(void)
{

}

