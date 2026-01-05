// encoding UTF-8
#ifndef _MAIN_C_
#define _MAIN_C_
/*********************************************************************************************************************/
#include "include/ca51f_config.h"
#include "include/ca51f3sfr.h"
#include "include/ca51f3xsfr.h"
#include "include/gpiodef_f3.h"
#include "include/system_clock.h"

#include "include/uart.h"
#include "include/delay.h"
#include <intrins.h>

#include <stdio.h>
#include <string.h>

#include "user_config.h"

/*********************************************************************************************************************/
void main(void)
{
	
#if (SYSCLK_SRC == PLL)
	Sys_Clk_Set_PLL(PLL_Multiple); // 设置系统时钟为PLL，PLL_Multiple为倍频倍数
#endif

	Uart1_Initial(115200); // 初始化UART1

	uart1_rx_buffer.head = 0;
	uart1_rx_buffer.tail = 0;
	uart1_rx_buffer.count = 0;
	memset(uart1_rx_buffer.buffer, 0, UART1_RX_BUF_SIZE);

	EA = 1; // 开全局中断

	// uart_printf("Uart1 Demo Code\n");
	printf("Uart1 Demo Code\n");

	while (1)
	{
		// printf("main circle\n");

		/*
			数组uart1_rx_buf为UART1接收buffer, uart1_rev.head和uart1_rev.tail为buffer的头尾指针，当头尾指针不相等时，表示
			buffer有接收到数据。本例程实现把UART1 RX接收到的数据通过UART1 TX发送出去。
		*/
		// if (uart1_rev.tail != uart1_rev.head) // 表示有数据待取
		// {
		// unsigned char data_temp;
		// 	uart1_rev.tail++;
		// 	uart1_rev.tail %= UART1_RX_BUF_SIZE;
		// 	data_temp = uart1_rx_buf[uart1_rev.tail]; // 从uart1_rx_buf取出数据

		// 	Uart1_PutChar(data_temp); // 把接收到的数据发送出去
		// }

		// uart_printf("main circle\n");
		

		// if (uart1_rx_buffer.count != 0)
		// { 
		// 	u8 byte = uart1_rxbuffer_get(); 
		// 	// S1BUF = byte;
		// 	Uart1_PutChar(byte);


		// }

		uart_process_data_packets();

		// delay_ms(500);
	}
}
#endif
