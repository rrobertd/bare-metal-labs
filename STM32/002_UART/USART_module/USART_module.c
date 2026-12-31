#include "Map.h"
#include "stm32f0xx.h"

void usart_cnfg(){

    // enabling the clock
    RCC->APB1ENR |= Map_RCC_APB1ENR_USART2EN;
    //GPIOA->ODR |= (1 << 5); // working correctly 

    USART2->CR1 &= ~(Map_USART2_CR1_UE);
    while ((USART2->CR1 & Map_USART2_CR1_UE) == 1){
        __NOP();
    }
    // GPIOA->ODR |= (1 << 5); // This one is correct too
    
    // Must by written only if USART is disabled UE=0
    USART2->CR1 &= ~(Map_USART2_CR1_M0);
    USART2->CR1 &= ~(Map_USART2_CR1_M1);
    USART2->CR1 &= ~(Map_USART2_CR1_OVER8);
    USART2->CR1 &= ~(Map_USART2_CR1_PCE);

    USART2->CR2 &= ~(Map_USART2_CR2_MSBFIRST);
    USART2->CR2 &= ~(Map_USART2_CR2_DATAINV);
    USART2->CR2 &= ~(Map_USART2_CR2_TXINV);
    USART2->CR2 &= ~(Map_USART2_CR2_SWAP);
    USART2->CR2 &= ~(Map_USART2_CR2_STOP0 | Map_USART2_CR2_STOP1);
    USART2->CR2 &= ~(Map_USART2_CR2_CLKEN);

    USART2->CR3 &= ~(Map_USRAT2_CR3_DEM);
    USART2->CR3 &= ~(Map_USART2_CR3_DDRE);
    USART2->CR3 |= Map_USART2_CR3_OVRDIS;
    USART2->CR3 |= Map_USART2_CR3_ONEBIT;
    USART2->CR3 &= ~(Map_USART2_CR3_CTSE);
    USART2->CR3 &= ~(Map_USART2_CR3_RTSE);
    USART2->CR3 &= ~(Map_USART2_CR3_HDSEL);

    USART2->BRR = Map_USART2_BRR_USARTDIV;


    // Not specified if USART must be disabled
    USART2->CR1 &= ~(Map_USART2_CR1_RTOIE);
    USART2->CR1 &= ~(Map_USART2_CR1_CMIE);
    USART2->CR1 &= ~(Map_USART2_CR1_MME);
    USART2->CR1 &= ~(Map_USART2_CR1_TXEIE);
    USART2->CR1 &= ~(Map_USART2_CR1_TCIE);      // Only to create a PoW
    USART2->CR1 |= Map_USART2_CR1_TE;

    USART2->CR2 &= ~(Map_USART2_CR2_ABREN);

    USART2->CR3 &= ~(Map_USART2_CR3_CTSIE);

    USART2->CR3 |= Map_USART2_CR3_DMAT;
    USART2->CR3 |= Map_USART2_CR3_DMAR;
    USART2->CR3 &= ~(Map_USART2_CR3_EIE);


    // GPIOA MODER setup
    GPIOA->MODER &= ~(Map_GPIOA_MODER2_0);
    GPIOA->MODER |= Map_GPIOA_MODER2_1;
    GPIOA->MODER &= ~(Map_GPIOA_MODER3_0);
    GPIOA->MODER |= Map_GPIOA_MODER3_1;


    // GPIOA AFRL
    GPIOA->AFR[0] |= Map_GPIOA_AFRL_AFSEL2;
    GPIOA->AFR[0] |= Map_GPIOA_AFRL_AFSEL3;

    USART2->CR1 |= Map_USART2_CR1_UE;
    //if (RCC->APB1ENR & Map_RCC_APB1ENR_USART2EN){GPIOA->ODR |= (1 << 5);};
    while (!(USART2->CR1 & Map_USART2_CR1_UE)){  // Here was the bug with the
        __NOP();
        //GPIOA->ODR |= (1 << 5);
    }

    // GPIOA->ODR |= (1 << 5); // This was wrong - fixed it

}


void usart_send (uint8_t msg){

    while (!(USART2->ISR & Map_USART2_ISR_TXE)){
        __NOP();
    }

    USART2->TDR = msg;

    while (!(USART2->ISR & Map_USART2_ISR_TC)){
        __NOP();
    }

    USART2->ICR = Map_USART2_ICR_TCCF;
}