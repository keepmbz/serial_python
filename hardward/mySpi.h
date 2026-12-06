#include "stm32f10x.h"

void mySpi_Init(void);
void mySpi_CS_Set(uint8_t bit);
void mySpi_SLK_Set(uint8_t bit);
void mySpi_MOSI_Set(uint8_t bit);
uint8_t mySpi_MISO_Get(void);
void mySpi_Start(void);
void mySpi_Stop(void);
uint8_t mySpi_SwapData(uint8_t data);