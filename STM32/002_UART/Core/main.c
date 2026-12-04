#include "Map.h"
#include "stm32f0xx.h"
#include "USART_module.h"
#include "delay_ms.h"

void setup(){

    // Need to config clocks here
    RCC->AHBENR |= Map_RCC_AHBENR_GPIODEN;
    RCC->APB1ENR |= Map_RCC_AHBENR_USART2EN;

    // delay initialization
    delay_setup();

    // using function from usart module
    usart_cnfg();

}

int main (){

    // To implement: a function which will send data in specified time intervals
    // Then implement a ISR to make a different message apear after a button was pressed 
    uint16_t time = 1000;
    USART2->TDR = 0x10110100;
    delay_ms(time);

}