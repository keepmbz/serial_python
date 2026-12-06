#include "stm32f10x.h"

void mygpio_init(uint32_t gpioabc);                                                    // 初始化GPIO
void open_gpiopin(GPIO_TypeDef *gpiox, uint16_t gpio_pin, GPIOMode_TypeDef gpio_mode); // 设置gpio