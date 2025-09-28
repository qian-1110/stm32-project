#include "stm32f10x.h"
#include "mo.h"
#include "myusart.h"
#include "delay.h"
#include <string.h>

// 自定义整数转字符串函数
char* my_itoa(int num, char* str, int base) {
    int i = 0;
    int is_negative = 0;
    unsigned int n;

    // 处理0的情况
    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return str;
    }

    // 处理负数，仅支持十进制
    if (num < 0 && base == 10) {
        is_negative = 1;
        n = (unsigned int)(-num);
    } else {
        n = (unsigned int)num;
    }

    // 转换数字
    while (n != 0) {
        int rem = n % base;
        str[i++] = (rem > 9) ? (rem - 10) + 'a' : rem + '0';
        n = n / base;
    }

    // 添加负号
    if (is_negative) {
        str[i++] = '-';
    }

    // 添加字符串结束符
    str[i] = '\0';

    // 反转字符串
    int len = i;
    for (int j = 0; j < len / 2; j++) {
        char temp = str[j];
        str[j] = str[len - j - 1];
        str[len - j - 1] = temp;
    }

    return str;
}

// 小车状态和速度定义
#define CAR_STOP     0
#define CAR_FORWARD  1
#define CAR_BACKWARD 2
#define CAR_LEFT     3
#define CAR_RIGHT    4

uint8_t car_state = CAR_STOP;
uint8_t car_speed = 100;  // 初始速度

// 蓝牙指令处理
void HandleBluetoothCmd(uint8_t cmd) {
    char speed_str[16];  // 用于存储速度的字符串表示
    switch(cmd) {
        case 'f':  // 前进
            car_state = CAR_FORWARD;
            Car_Forward(car_speed);
            USART2_SendString((uint8_t*)"前进,速度:");
            USART2_SendString((uint8_t*)my_itoa(car_speed, speed_str, 10));
            USART2_SendString((uint8_t*)"\r\n");
            break;
            
        case 'b':  // 后退
            car_state = CAR_BACKWARD;
            Car_Backward(car_speed);
            USART2_SendString((uint8_t*)"后退,速度:");
            USART2_SendString((uint8_t*)my_itoa(car_speed, speed_str, 10));
            USART2_SendString((uint8_t*)"\r\n");
            break;
            
        case 'l':  // 左转
            car_state = CAR_LEFT;
            Car_Left(car_speed);
            USART2_SendString((uint8_t*)"左转,速度:");
            USART2_SendString((uint8_t*)my_itoa(car_speed, speed_str, 10));
            USART2_SendString((uint8_t*)"\r\n");
            break;
            
        case 'r':  // 右转
            car_state = CAR_RIGHT;
            Car_Right(car_speed);
            USART2_SendString((uint8_t*)"右转,速度:");
            USART2_SendString((uint8_t*)my_itoa(car_speed, speed_str, 10));
            USART2_SendString((uint8_t*)"\r\n");
            break;
            
        case 's':  // 停止
            car_state = CAR_STOP;
            Car_Stop();
            USART2_SendString((uint8_t*)"已停止\r\n");
            break;
            
        case '+':  // 加速
            if(car_speed < 250) car_speed += 50;
            USART2_SendString((uint8_t*)"速度增加到:");
            USART2_SendString((uint8_t*)my_itoa(car_speed, speed_str, 10));
            USART2_SendString((uint8_t*)"\r\n");
            // 根据当前状态更新电机
            switch(car_state) {
                case CAR_FORWARD: Car_Forward(car_speed); break;
                case CAR_BACKWARD: Car_Backward(car_speed); break;
                case CAR_LEFT: Car_Left(car_speed); break;
                case CAR_RIGHT: Car_Right(car_speed); break;
            }
            break;
            
        case '-':  // 减速
            if(car_speed > 50) car_speed -= 10;
            USART2_SendString((uint8_t*)"速度减少到:");
            USART2_SendString((uint8_t*)my_itoa(car_speed, speed_str, 10));
            USART2_SendString((uint8_t*)"\r\n");
            // 根据当前状态更新电机
            switch(car_state) {
                case CAR_FORWARD: Car_Forward(car_speed); break;
                case CAR_BACKWARD: Car_Backward(car_speed); break;
                case CAR_LEFT: Car_Left(car_speed); break;
                case CAR_RIGHT: Car_Right(car_speed); break;
            }
            break;
    }
}
void RCC_Configuration(void) {
    RCC_HSEConfig(RCC_HSE_ON);
    while(RCC_GetFlagStatus(RCC_FLAG_HSERDY) == RESET);
    
    RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9);
    RCC_PLLCmd(ENABLE);
    while(RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET);
    
    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
    RCC_HCLKConfig(RCC_SYSCLK_Div1);
    RCC_PCLK1Config(RCC_HCLK_Div2);
    RCC_PCLK2Config(RCC_HCLK_Div1);
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | 
                          RCC_APB2Periph_TIM1 | RCC_APB2Periph_USART1 |
                          RCC_APB2Periph_AFIO, ENABLE);
                          
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3 | RCC_APB1Periph_USART2, ENABLE);
}



int main(void) {
    // 初始化系统
    RCC_Configuration();
    Motor_Init();
    USART2_Init(9600);  // 初始化蓝牙模块所用的串口
    
    // 发送初始化完成信息
    USART2_SendString((uint8_t*)"智能小车初始化完成\r\n");
    USART2_SendString((uint8_t*)"控制指令: f(前进) b(后退) l(左转) r(右转) s(停止) +(加速) -(减速)\r\n");
    
    while(1) {
        // 检查是否收到蓝牙数据
        if(USART_GetFlagStatus(USART2, USART_FLAG_RXNE) != RESET) {
            uint8_t cmd = USART2_ReceiveByte();
            HandleBluetoothCmd(cmd);
        }
        
        
    }
}



