#include "myExti.h"
#include "mygpio_init.h"
/**
 * @brief 初始化外部中断
 * @note  配置指定的GPIO引脚为外部中断输入模式
 */

void set_Exti_nvic(uint8_t state)
{
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = EXTI0_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = (FunctionalState)state;
    NVIC_Init(&NVIC_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel = EXTI1_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelCmd = (FunctionalState)state;
    NVIC_Init(&NVIC_InitStruct);
}

void myExit_Init(void)
{
    mygpio_init(RCC_APB2Periph_GPIOB);
    open_gpiopin(GPIOB, GPIO_Pin_0 | GPIO_Pin_1, GPIO_Mode_IPU);
    mygpio_init(RCC_APB2Periph_AFIO);

    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource0);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource1);

    EXTI_InitTypeDef exti_initstruct;
    exti_initstruct.EXTI_Line = EXTI_Line0 | EXTI_Line1;
    exti_initstruct.EXTI_Mode = EXTI_Mode_Interrupt;
    exti_initstruct.EXTI_Trigger = EXTI_Trigger_Falling;
    exti_initstruct.EXTI_LineCmd = ENABLE;
    EXTI_Init(&exti_initstruct);

    set_Exti_nvic(1);
}
