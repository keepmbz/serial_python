#include "mygpio_init.h"

void mygpio_init(uint32_t gpioabc)
{
    RCC_APB2PeriphClockCmd(gpioabc, ENABLE);
}

void open_gpiopin(GPIO_TypeDef *gpiox, uint16_t gpio_pin, GPIOMode_TypeDef gpio_mode)
{
    GPIO_InitTypeDef gpio_initstruct;
    gpio_initstruct.GPIO_Pin = gpio_pin;
    gpio_initstruct.GPIO_Mode = gpio_mode;
    gpio_initstruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(gpiox, &gpio_initstruct);
}