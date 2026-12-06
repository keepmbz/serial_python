#include "OLED.h"
#include "delay.h"
#include "myExti.h"
#include "myTim.h"
#include "mygpio_init.h"
#include "stm32f10x.h"
#include "uart.h"

uint16_t old_value = 101;
uint16_t value;
uint8_t flag = 0;

int main(void)
{
    OLED_Power_Init();
    OLED_Init();
    mygpio_init(RCC_APB2Periph_GPIOA);
    myExit_Init();
    Uart_Init();
    while (1)
    {
        if (flag == 1)
        {
            if (value != old_value)
            {
                Uart_SendByte(value);
                old_value = value;
                OLED_ShowNum(1, 1, value, 3);
            }
        }
    }
}

void EXTI0_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line0) == SET)
    {
        EXTI_ClearITPendingBit(EXTI_Line0);
        if (flag)
        {
            if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) == 0 && GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 1)
            {
                if (value != 100)
                {
                    value += 2;
                }
            }
        }
    }
}

void EXTI1_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line1) == SET)
    {
        EXTI_ClearITPendingBit(EXTI_Line1);
        if (flag)
        {
            if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) == 1 && GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
            {

                if (value != 0)
                {
                    value -= 2;
                }
            }
        }
    }
}

void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
    {
        value = USART_ReceiveData(USART1);
        flag = 1;
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}