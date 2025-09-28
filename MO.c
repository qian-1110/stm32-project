#include "mo.h"
#include "stm32f10x.h"

// 初始化电机控制
void Motor_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;
    
    // 使能时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOA | 
                          RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    
    // 配置方向控制引脚（推挽输出）
    GPIO_InitStructure.GPIO_Pin = MOTOR_AIN1_PIN | MOTOR_AIN2_PIN | 
                                 MOTOR_BIN1_PIN | MOTOR_BIN2_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MOTOR_PORT, &GPIO_InitStructure);
    
    // 配置PWM引脚（复用推挽输出）
    GPIO_InitStructure.GPIO_Pin = MOTOR_PWMA_PIN | MOTOR_PWMB_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MOTOR_PWM_PORT, &GPIO_InitStructure);
    
    // 配置TIM3产生PWM
    TIM_TimeBaseStructure.TIM_Period = 255;  // PWM周期，决定频率
    TIM_TimeBaseStructure.TIM_Prescaler = 71; // 分频，72MHz/72=1MHz
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
    
    // 配置PWM通道
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 0;  // 初始占空比0
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    
    // 左电机PWM（TIM3_CH1）
    TIM_OC1Init(TIM3, &TIM_OCInitStructure);
    TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
    
    // 右电机PWM（TIM3_CH2）
    TIM_OC2Init(TIM3, &TIM_OCInitStructure);
    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
    
    // 启动定时器
    TIM_ARRPreloadConfig(TIM3, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
    
    // 初始停止状态
    Car_Stop();
}

// 设置电机速度（0-255）
void Motor_SetSpeed(uint8_t left_speed, uint8_t right_speed) {
    TIM3->CCR1 = left_speed;  // 左电机PWM
    TIM3->CCR2 = right_speed; // 右电机PWM
}

// 设置电机方向
void Motor_SetDir(Motor_Dir left_dir, Motor_Dir right_dir) {
    // 左电机方向（AIN1和AIN2）
    switch(left_dir) {
        case FORWARD:
            GPIO_SetBits(MOTOR_PORT, MOTOR_AIN1_PIN);
            GPIO_ResetBits(MOTOR_PORT, MOTOR_AIN2_PIN);
            break;
        case BACKWARD:
            GPIO_ResetBits(MOTOR_PORT, MOTOR_AIN1_PIN);
            GPIO_SetBits(MOTOR_PORT, MOTOR_AIN2_PIN);
            break;
        default: // STOP
            GPIO_ResetBits(MOTOR_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);
            break;
    }
    
    // 右电机方向（BIN1和BIN2）
    switch(right_dir) {
        case FORWARD:
            GPIO_SetBits(MOTOR_PORT, MOTOR_BIN1_PIN);
            GPIO_ResetBits(MOTOR_PORT, MOTOR_BIN2_PIN);
            break;
        case BACKWARD:
            GPIO_ResetBits(MOTOR_PORT, MOTOR_BIN1_PIN);
            GPIO_SetBits(MOTOR_PORT, MOTOR_BIN2_PIN);
            break;
        default: // STOP
            GPIO_ResetBits(MOTOR_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
            break;
    }
}

// 前进
void Car_Forward(uint8_t speed) {
    Motor_SetDir(FORWARD, FORWARD);
    Motor_SetSpeed(speed, speed);
}

// 后退
void Car_Backward(uint8_t speed) {
    Motor_SetDir(BACKWARD, BACKWARD);
    Motor_SetSpeed(speed, speed);
}

// 左转
void Car_Left(uint8_t speed) {
    Motor_SetDir(STOP, FORWARD);  // 左停右行
    Motor_SetSpeed(0, speed);
}

// 右转
void Car_Right(uint8_t speed) {
    Motor_SetDir(FORWARD, STOP);  // 右停左行
    Motor_SetSpeed(speed, 0);
}

// 停止
void Car_Stop(void) {
    Motor_SetDir(STOP, STOP);
    Motor_SetSpeed(0, 0);
}
    