#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"
#include <stdio.h>

// USART2配置（用于HC-06蓝牙模块）
#define USART2_GPIO_PORT    GPIOA
#define USART2_TX_PIN       GPIO_Pin_2
#define USART2_RX_PIN       GPIO_Pin_3
#define USART2_CLK          RCC_APB1Periph_USART2
#define USART2_GPIO_CLK     RCC_APB2Periph_GPIOA

// 函数声明
void USART2_Init(uint32_t baudrate);
void USART2_SendByte(uint8_t data);
void USART2_SendString(uint8_t *str);
uint8_t USART2_ReceiveByte(void);
uint8_t USART2_GetReceivedData(void);

#endif
