#ifndef USART_MODULE_H_
#define USART_MODULE_H_

#include "Map.h"
#include "stm32f0xx.h"

void usart_cnfg();

void usart_send(uint8_t msg);

#endif /* USART_MODULE_H */