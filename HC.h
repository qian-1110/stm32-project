#ifndef HC_SR04_H
#define HC_SR04_H

#include "stm32f10x.h"

// HC-SR04引脚定义
#define TRIG_PORT    GPIOA
#define TRIG_PIN     GPIO_Pin_8
#define ECHO_PORT    GPIOA
#define ECHO_PIN     GPIO_Pin_9

// 函数声明
void HC_SR04_Init(void);
float HC_SR04_GetDistance(void);

#endif
