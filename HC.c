#include "hc.h"
#include "Delay.h"

// 全局变量存储ECHO脉冲宽度（微秒）
static uint32_t echo_pulse_width = 0;

// 初始化HC-SR04模块
void HC_SR04_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_ICInitTypeDef TIM_ICInitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    // 使能GPIOA和TIM2时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    
    // 配置TRIG引脚为推挽输出
    GPIO_InitStructure.GPIO_Pin = TRIG_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(TRIG_PORT, &GPIO_InitStructure);
    
    // 初始化为低电平
    GPIO_ResetBits(TRIG_PORT, TRIG_PIN);
    
    // 配置ECHO引脚为输入，复用功能
    GPIO_InitStructure.GPIO_Pin = ECHO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;  // 下拉输入
    GPIO_Init(ECHO_PORT, &GPIO_InitStructure);
    
    // 配置TIM2用于测量ECHO脉冲宽度
    // 时基配置：72MHz / 72 = 1MHz，即1us计数一次
    TIM_TimeBaseStructure.TIM_Period = 0xFFFF;  // 最大计数
    TIM_TimeBaseStructure.TIM_Prescaler = 71;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    
    // 配置TIM2通道1为输入捕获
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
    TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;  // 上升沿捕获
    TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
    TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    TIM_ICInitStructure.TIM_ICFilter = 0x00;
    TIM_ICInit(TIM2, &TIM_ICInitStructure);
    
    // 使能TIM2更新中断和捕获中断
    TIM_ITConfig(TIM2, TIM_IT_Update | TIM_IT_CC1, ENABLE);
    
    // 配置中断优先级
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    // 启动定时器
    TIM_Cmd(TIM2, ENABLE);
}

// 发送10us的TRIG脉冲
static void HC_SR04_Trigger(void) {
    GPIO_SetBits(TRIG_PORT, TRIG_PIN);
    Delay_us(10);  // 至少10us的触发脉冲
    GPIO_ResetBits(TRIG_PORT, TRIG_PIN);
}

// 获取距离（单位：厘米）
float HC_SR04_GetDistance(void) {
    float distance;
    
    // 发送触发脉冲
    HC_SR04_Trigger();
    
    // 等待测量完成（最多等待30ms，对应最大测量距离约5米）
    Delay_ms(30);
    
    // 计算距离：声速约343m/s = 0.0343cm/us，往返路程需除以2
    distance = (echo_pulse_width * 0.0343f) / 2.0f;
    
    // 距离超出合理范围（0-500cm）返回0
    if(distance < 2 || distance > 500) {
        return 0;
    }
    
    return distance;
}

// TIM2中断服务函数，用于测量ECHO脉冲宽度
void TIM2_IRQHandler(void) {
    static uint8_t capture_state = 0;
    static uint32_t capture_value = 0;
    
    // 溢出中断（防止无限等待）
    if(TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) {
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
        capture_state = 0;  // 重置捕获状态
    }
    
    // 捕获中断
    if(TIM_GetITStatus(TIM2, TIM_IT_CC1) != RESET) {
        TIM_ClearITPendingBit(TIM2, TIM_IT_CC1);
        
        if(capture_state == 0) {
            // 上升沿捕获：记录开始时间
            capture_value = TIM_GetCapture1(TIM2);
            // 切换为下降沿捕获
            TIM_OC1PolarityConfig(TIM2, TIM_ICPolarity_Falling);
            capture_state = 1;
        } else if(capture_state == 1) {
            // 下降沿捕获：计算脉冲宽度
            echo_pulse_width = TIM_GetCapture1(TIM2) - capture_value;
            // 切换为上升沿捕获
            TIM_OC1PolarityConfig(TIM2, TIM_ICPolarity_Rising);
            capture_state = 0;
        }
    }
}
