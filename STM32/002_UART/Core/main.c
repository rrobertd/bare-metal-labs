#include "Map.h"
#include "stm32f0xx.h"
#include "USART_module.h"
#include "delay_ms.h"

void setup(){

    // Need to config clocks here
    RCC->AHBENR |= Map_RCC_AHBENR_GPIOAEN;
    RCC->APB1ENR |= Map_RCC_AHBENR_USART2EN;

    // GPIOA MODER setup
    GPIOA->MODER &= ~(Map_GPIOA_MODER2_0);
    GPIOA->MODER |= Map_GPIOA_MODER2_1
    GPIOA->MODER &= ~(Map_GPIOA_MODER3_0);
    GPIOA->MODER |= Map_GPIOA_MODER3_1;
    GPIOA->MODER &= ~(Map_GPIOA_MODER5_1);
    GPIOA->MODER |= Map_GPIOA_MODER5_0;

    // GPIOA OTYPER and PUPDR config
    GPIOA->OTYPER &= ~(Map_GPIOA_OTYPER5);
    GPIOA->PUPDR |= Map_GPIOA_PUPDR5_0;
    GPIOA->PUPDR &= ~(Map_GPIOA_PUPDR5_1);

    // GPIOA AFRL
    GPIOA->AFR[0] |= Map_GPIOA_AFRL_AFSEL2;
    GPIOA->AFR[0] |= Map_GPIOA_AFRL_AFSEL3;

    // delay initialization
    delay_setup();

    // using function from usart module
    usart_cnfg();

}

int main (){

    // setup
    setup();

    // To implement: a function which will send data in specified time intervals
    // Then implement a ISR to make a different message apear after a button was pressed 
    uint16_t time = 1000;
    uint16_t msg = 0b10110100;
    while(1){
        GPIOA->ODR |= (1 << 5);
        while (!(USART2->ISR & Map_USART2_ISR_TXE)){ 
        USART2->TDR = msg;
        GPIOA->ODR &= ~(1 << 5);
        delay_ms(time);
    }
}

}