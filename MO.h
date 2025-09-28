#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f10x.h"

// 电机方向控制引脚定义（调整为PB口，避免与USART2冲突）
#define MOTOR_AIN1_PIN    GPIO_Pin_0
#define MOTOR_AIN2_PIN    GPIO_Pin_1
#define MOTOR_BIN1_PIN    GPIO_Pin_10
#define MOTOR_BIN2_PIN    GPIO_Pin_11
#define MOTOR_PORT        GPIOB

// PWM引脚定义（PA6和PA7，TIM3通道）
#define MOTOR_PWMA_PIN    GPIO_Pin_6
#define MOTOR_PWMB_PIN    GPIO_Pin_7
#define MOTOR_PWM_PORT    GPIOA

// 电机方向枚举
typedef enum {
    STOP,
    FORWARD,
    BACKWARD
} Motor_Dir;

// 函数声明
void Motor_Init(void);
void Motor_SetSpeed(uint8_t left_speed, uint8_t right_speed);
void Motor_SetDir(Motor_Dir left_dir, Motor_Dir right_dir);
void Car_Forward(uint8_t speed);
void Car_Backward(uint8_t speed);
void Car_Left(uint8_t speed);
void Car_Right(uint8_t speed);
void Car_Stop(void);

#endif

