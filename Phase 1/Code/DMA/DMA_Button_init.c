#include<stdint.h>
#include "stm32f407xx.h"

//For Button_init 

void button_init(void);
#define BASE_ADDR_OF_GPIOA_PERI GPIOA

int main (void) {
    
    button_init();

}

void button_init(void) 
{
  //Button is connected to PA0. 
  
  GPIO_TypeDef *pGPIOA;
  pGPIOA = BASE_ADDR_OF_GPIOA_PERI;
  
  RCC_TypeDef *pRCC;
  pRCC = RCC;
  
  EXTI_TypeDef *pEXTI;
  pEXTI = EXTI;
  
  SYSCFG_TypeDef *pSYSCFG;
  pSYSCFG = SYSCFG;
  
  
  // 1) Enable the peripheral clock for the GPIOA peripheral
  
  pRCC -> AHB1ENR |= (1 << 2);
  
  // 2) Keep the GPIO pin in input mode 
  
  pGPIOA -> MODER &= ~(0x3 << 26);
  
  // 3) Configure the edge deletion on that gpio pin 
  
  pEXTI -> |= (1 << 13);
  
  // 4) Enable the interrupt over that pin 
  
  pEXTI -> IMR |= (1 << 13);
  
  // 5) Enable the interrupt over that GPIO pin in NVIC register of the processor 
  
  NVIC_EnableIRQ(EXTI15_10_IRQn);
  
  // 6) Configuring the SYSCFG CR4 register 
  
  pSYSFG -> EXTICR[3] &= ~(0xF << 4);  //clearing 
  pSYSFG -> EXTICR[3] |= (0x2 << 4);   set//

}
 
  
  
  

