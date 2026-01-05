// encoding UTF-8

#include "include/ca51f_config.h"
#include "include/ca51f3sfr.h"
#include "include/ca51f3xsfr.h"
#include "include/gpiodef_f3.h"

#include "include/uart.h"
#include <intrins.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <absacc.h>

#include "user_config.h"
/*********************************************************************************************************************/
/*********************************************************************************************************************/

volatile T_Buf_Info xdata uart1_send;
volatile T_Buf_Info xdata uart1_rev;
volatile unsigned char xdata uart1_tx_buf[UART1_TX_BUF_SIZE];
volatile unsigned char xdata uart1_rx_buf[UART1_RX_BUF_SIZE];
volatile bit uart1_tx_flag;

volatile uart1_rx_buffer_t uart1_rx_buffer;

// 重写putchar()函数
extern void Uart1_PutChar(unsigned char senddata); // 函数声明
char putchar(char c)
{
	Uart1_PutChar(c);
	return c;
}

void Uart1_Initial(unsigned long int baudrate)
{
	unsigned int value_temp;

	uart1_send.head = 0;
	uart1_send.tail = 0;
	uart1_rev.head = 0;
	uart1_rev.tail = 0;
	uart1_tx_flag = 0;

	value_temp = 0x400 - FOSC / (baudrate * 32);

	P12F = P12_UART1_RX_SETTING;
	P11F = P11_UART1_TX_SETTING;

	// UART 1 波特率配置寄存器：
	S1RELH = (unsigned char)(value_temp >> 8);
	S1RELL = (unsigned char)(value_temp);

	S1CON = 0xD0;
	ES1 = 1;
}

void Uart1_PutChar(unsigned char bdat)
{
	unsigned char free_space;
	unsigned char tail_tmp;
	while (1)
	{
		tail_tmp = uart1_send.tail;
		if (uart1_send.head < tail_tmp)
		{
			free_space = tail_tmp - uart1_send.head;
		}
		else
		{
			free_space = UART1_TX_BUF_SIZE + tail_tmp - uart1_send.head;
		}

		if (free_space > 1)
		{
			ES1 = 0; // 关闭串口中断
			uart1_send.head++;
			uart1_send.head %= UART1_TX_BUF_SIZE;
			uart1_tx_buf[uart1_send.head] = bdat;
			if (!uart1_tx_flag)
			{
				ES1 = 1; // 打开串口中断
				uart1_send.tail++;
				uart1_send.tail %= UART1_TX_BUF_SIZE;
				S1BUF = uart1_tx_buf[uart1_send.tail];
				uart1_tx_flag = 1;
			}
			else
			{
				ES1 = 1; // 打开串口中断
			}
			break;
		}
	}
}

u8 uart1_rxbuffer_get_count(void)
{
	return uart1_rx_buffer.count;
}

u8 uart1_rxbuffer_get(void)
{
	u8 rxbyte;

	if (0 == uart1_rx_buffer.count)
	{
		// 缓冲区空
		return 0;
	}

	// 先偏移索引，再取出数据
	uart1_rx_buffer.tail = (uart1_rx_buffer.tail + 1) % UART1_RX_BUF_SIZE;
	rxbyte = uart1_rx_buffer.buffer[uart1_rx_buffer.tail];
	
	uart1_rx_buffer.count--;

	return rxbyte;
}

void uart1_rxbuffer_put(u8 byte)
{
	// 目前的逻辑：缓冲区满，覆盖旧的数据

	// 先偏移索引，再存放数据
	uart1_rx_buffer.head = (uart1_rx_buffer.head + 1) % UART1_RX_BUF_SIZE;
	uart1_rx_buffer.buffer[uart1_rx_buffer.head] = byte;
	
	uart1_rx_buffer.count++;

	if (uart1_rx_buffer.count > UART1_RX_BUF_SIZE)
	{
		uart1_rx_buffer.count = UART1_RX_BUF_SIZE;
	}
}

/*
	这里的串口中断，数据从环形缓冲区的头部插入，从尾部取出
*/
void UART1_ISR(void) interrupt 6
{
	if (S1CON & 0x01) // 接收中断
	{ 
		S1CON = (S1CON & 0xFC) | 0x01; // 必须要写成这种形式，写出其他形式，可能会出错
		// S1CON |= (0x01 << 0); // 写1 清除 接收中断标志（可能会有问题）

		// uart1_rev.head++;
		// uart1_rev.head %= UART1_RX_BUF_SIZE;
		// uart1_rx_buf[uart1_rev.head] = S1BUF;

		uart1_rxbuffer_put(S1BUF);
	}

	if (S1CON & (0x01 << 1)) // 发送中断
	{
		S1CON = (S1CON & 0xFC) | 0x02; // 写1 清除 发送中断标志  // 必须要写成这种形式，写出其他形式，可能会出错
		// S1CON |= (0x01 << 1); // 写1 清除 发送中断标志（可能会有问题）

		if (uart1_send.head != uart1_send.tail)
		{
			uart1_send.tail++;
			uart1_send.tail %= UART1_TX_BUF_SIZE;
			S1BUF = uart1_tx_buf[uart1_send.tail];
		}
		else
		{
			uart1_tx_flag = 0;
		}
	}
}

void UartPutStr(char *str)
{
	while (*str)
	{
		Uart1_PutChar(*str++);
	}
}

// void uart_printf(char *fmt, ...)
// {
// 	va_list ap;
// 	char xdata string[256];
// 	va_start(ap, fmt);
// 	vsprintf(string, fmt, ap);
// 	UartPutStr(string);
// 	va_end(ap);
// }
