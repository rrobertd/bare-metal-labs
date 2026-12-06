#include "Map.h"
#include "stm32f0xx.h"
#include "USART_module.h"
#include "delay_ms.h"

void setup(){

    // Need to config clocks here
    RCC->AHBENR |= Map_RCC_AHBENR_GPIOAEN;

    // GPIOA Moder setup for LED2(user)
    GPIOA->MODER &= ~(Map_GPIOA_MODER5_1);
    GPIOA->MODER |= Map_GPIOA_MODER5_0;

    // GPIOA OTYPER and PUPDR config
    GPIOA->OTYPER &= ~(Map_GPIOA_OTYPER5);
    GPIOA->PUPDR &= ~(Map_GPIOA_PUPDR5_1 | Map_GPIOA_PUPDR5_0);


    // delay initialization
    delay_setup();

    // using function from usart module
    usart_cnfg();

}

int main (){

    // setup
    setup();
    //GPIOA->ODR |= (1 << 5);

    // To implement: a function which will send data in specified time intervals
    // Then implement a ISR to make a different message apear after a button was pressed 
    uint16_t time = 2000;
    uint16_t msg = 0b11100111;
    while(1){
        //GPIOA->ODR |= (1 << 5);
        //while (!(USART2->ISR & Map_USART2_ISR_TXE)){ 
        USART2->TDR = msg;
        //GPIOA->ODR &= ~(1 << 5);
        delay_ms(time);
        GPIOA->ODR ^= (1 <<5);
    //}
}

}