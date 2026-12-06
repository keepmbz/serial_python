#include "mySpi.h"
#include "mygpio_init.h"

void mySpi_CS_Set(uint8_t bit)
{
    GPIO_WriteBit(GPIOA, GPIO_Pin_4, (BitAction)bit);
}

void mySpi_SLK_Set(uint8_t bit)
{
    GPIO_WriteBit(GPIOA, GPIO_Pin_5, (BitAction)bit);
}

void mySpi_MOSI_Set(uint8_t bit)
{
    GPIO_WriteBit(GPIOA, GPIO_Pin_7, (BitAction)bit);
}

uint8_t mySpi_MISO_Get()
{
    return GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_6);
}

void mySpi_Init(void)
{
    mygpio_init(RCC_APB2Periph_GPIOA);
    open_gpiopin(GPIOA, GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7, GPIO_Mode_Out_PP);
    open_gpiopin(GPIOA, GPIO_Pin_6, GPIO_Mode_IPU);

    mySpi_CS_Set(1);
    mySpi_SLK_Set(0);
}

void mySpi_Start(void)
{
    mySpi_CS_Set(0);
}

void mySpi_Stop(void)
{
    mySpi_CS_Set(1);
}

uint8_t mySpi_SwapData(uint8_t data)
{
    uint8_t i;
    for (i = 0; i < 8; i++)
    {
        mySpi_MOSI_Set(data & 0x80); // 取出最高位放到MOSI
        mySpi_SLK_Set(1);            // SCK上升沿，Flash采样MOSI
        if (mySpi_MISO_Get() == 1)
            data |= 0x01;
        mySpi_SLK_Set(0); // SCK下降沿，Flash输出MISO
        data <<= 1;       // 左移，下一位到最高位
    }
    return data;
}