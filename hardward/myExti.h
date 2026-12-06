#include "stm32f10x.h"

/**
 * @brief 初始化外部中断
 * @note  配置指定的GPIO引脚为外部中断输入模式
 */
void myExit_Init(void);
uint8_t get_num_state(void);
void set_Exti_nvic(uint8_t state);