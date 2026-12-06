#include "myTim.h"

void myTIM_Init(void)
{
    // 初始化TIM2
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    TIM_InternalClockConfig(TIM2);
    TIM_TimeBaseInitTypeDef tim2_initstruct;
    tim2_initstruct.TIM_Prescaler = 7200 - 1;
    tim2_initstruct.TIM_ClockDivision = TIM_CKD_DIV1;
    tim2_initstruct.TIM_CounterMode = TIM_CounterMode_Up;
    tim2_initstruct.TIM_Period = 100 - 1;
    TIM_TimeBaseInit(TIM2, &tim2_initstruct);

    TIM_OCInitTypeDef tim2_ocinitstruct;
    TIM_OCStructInit(&tim2_ocinitstruct);
    tim2_ocinitstruct.TIM_OCMode = TIM_OCMode_PWM1;
    tim2_ocinitstruct.TIM_Pulse = 0;
    tim2_ocinitstruct.TIM_OCPolarity = TIM_OCPolarity_High;
    tim2_ocinitstruct.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OC1Init(TIM2, &tim2_ocinitstruct);

    TIM_Cmd(TIM2, ENABLE);

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    // 初始化TIM3
    TIM_InternalClockConfig(TIM3);
    tim2_initstruct.TIM_Prescaler = 720 - 1;
    tim2_initstruct.TIM_ClockDivision = TIM_CKD_DIV1;
    tim2_initstruct.TIM_CounterMode = TIM_CounterMode_Up;
    tim2_initstruct.TIM_Period = 1000 - 1;
    TIM_TimeBaseInit(TIM3, &tim2_initstruct);

    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);

    TIM_ClearITPendingBit(TIM3, TIM_IT_Update);

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    TIM_Cmd(TIM3, ENABLE);
    // 初始化TIM4
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

    TIM_InternalClockConfig(TIM4);
    tim2_initstruct.TIM_Prescaler = 7200 - 1;
    tim2_initstruct.TIM_ClockDivision = TIM_CKD_DIV1;
    tim2_initstruct.TIM_CounterMode = TIM_CounterMode_Up;
    tim2_initstruct.TIM_Period = 200 - 1;
    TIM_TimeBaseInit(TIM4, &tim2_initstruct);

    TIM_ITConfig(TIM4, TIM_IT_Update, ENABLE);

    TIM_ClearITPendingBit(TIM4, TIM_IT_Update);

    NVIC_InitStruct.NVIC_IRQChannel = TIM4_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    TIM_Cmd(TIM4, ENABLE);
}
