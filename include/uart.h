#ifndef __UART_H__
#define __UART_H__

// #ifndef _UART_C_
// #define _UART_C_ 0
#include "user_typedef.h"

#define UART1_TX_BUF_SIZE 20
#define UART1_RX_BUF_SIZE 100

typedef struct
{
	unsigned char head;
	unsigned char tail;
} T_Buf_Info;

#ifdef _UART_C_
T_Buf_Info xdata uart1_send;
T_Buf_Info xdata uart1_rev;
unsigned char xdata uart1_tx_buf[UART1_TX_BUF_SIZE];
unsigned char xdata uart1_rx_buf[UART1_RX_BUF_SIZE];
bit uart1_tx_flag;
#else
extern T_Buf_Info xdata uart1_send;
extern T_Buf_Info xdata uart1_rev;
extern unsigned char xdata uart1_tx_buf[UART1_TX_BUF_SIZE];
extern unsigned char xdata uart1_rx_buf[UART1_RX_BUF_SIZE];
extern bit uart1_tx_flag;
#endif

// 增加环形缓冲区结构体
typedef struct
{
	u8 buffer[UART1_RX_BUF_SIZE];
	u8 head;
	u8 tail;
	u8 count;
} uart1_rx_buffer_t;

extern volatile uart1_rx_buffer_t uart1_rx_buffer;

void Uart1_PutChar(unsigned char bdat);
void Uart1_Initial(unsigned long int baudrate);

void uart_printf(char *fmt, ...);

u8 uart1_rxbuffer_get_count(void); // 获取接收缓冲区收到的数据个数
u8 uart1_rxbuffer_get(void);
void uart1_rxbuffer_put(u8 byte);

// #endif
/*********************************************************************************************************************/
#endif