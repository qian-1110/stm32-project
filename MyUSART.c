#include "myusart.h"

static uint8_t received_data = 0;
static uint8_t data_received = 0;

// 初始化USART2（PA2=TX, PA3=RX）
void USART2_Init(uint32_t baudrate) {
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    // 使能时钟
    RCC_APB2PeriphClockCmd(USART2_GPIO_CLK, ENABLE);
    RCC_APB1PeriphClockCmd(USART2_CLK, ENABLE);
    
    // 配置TX引脚（复用推挽输出）
    GPIO_InitStructure.GPIO_Pin = USART2_TX_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(USART2_GPIO_PORT, &GPIO_InitStructure);
    
    // 配置RX引脚（浮空输入）
    GPIO_InitStructure.GPIO_Pin = USART2_RX_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(USART2_GPIO_PORT, &GPIO_InitStructure);
    
    // 配置USART2参数
    USART_InitStructure.USART_BaudRate = baudrate;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART2, &USART_InitStructure);
    
    // 配置中断
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE); // 使能接收中断
    
    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    // 启动USART2
    USART_Cmd(USART2, ENABLE);
}

// 发送一个字节
void USART2_SendByte(uint8_t data) {
    USART_SendData(USART2, data);
    while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
}

// 发送字符串
void USART2_SendString(uint8_t *str) {
    while(*str) {
        USART2_SendByte(*str++);
    }
}

// 接收一个字节（轮询方式）
uint8_t USART2_ReceiveByte(void) {
    while(USART_GetFlagStatus(USART2, USART_FLAG_RXNE) == RESET);
    return USART_ReceiveData(USART2);
}

// 中断服务函数
void USART2_IRQHandler(void) {
    if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) {
        received_data = USART_ReceiveData(USART2);
        data_received = 1;
        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }
}

// 获取接收到的数据
uint8_t USART2_GetReceivedData(void) {
    data_received = 0;
    return received_data;
}

// 重定向printf到USART2
int fputc(int ch, FILE *f) {
    USART2_SendByte((uint8_t)ch);
    return ch;
}

