#include "uart.h"
#include "mygpio_init.h"

void Uart_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    open_gpiopin(GPIOA, GPIO_Pin_9, GPIO_Mode_AF_PP);
    open_gpiopin(GPIOA, GPIO_Pin_10, GPIO_Mode_IPU);

    USART_InitTypeDef uart_InitStruct;
    uart_InitStruct.USART_BaudRate = 115200;
    uart_InitStruct.USART_WordLength = USART_WordLength_8b;
    uart_InitStruct.USART_StopBits = USART_StopBits_1;
    uart_InitStruct.USART_Parity = USART_Parity_No;
    uart_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    uart_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_Init(USART1, &uart_InitStruct);

    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    NVIC_InitTypeDef NVICic;
    NVICic.NVIC_IRQChannel = USART1_IRQn;
    NVICic.NVIC_IRQChannelPreemptionPriority = 0;
    NVICic.NVIC_IRQChannelSubPriority = 0;
    NVICic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVICic);

    USART_Cmd(USART1, ENABLE);
}

void Uart_SendByte(uint8_t byte)
{
    USART_SendData(USART1, byte);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET)
        ;
}
