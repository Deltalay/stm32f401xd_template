#include "stm32f401xc.h"

void delay(volatile uint32_t count) {
    while (count--) {
        __NOP();
    }
}

int main(void) {
    // 1. Enable GPIOC Clock in RCC
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    // 2. Configure PC13 as Output (Bits 27:26 = 01)
    GPIOC->MODER &= ~(GPIO_MODER_MODE13_Msk);
    GPIOC->MODER |= (1U << GPIO_MODER_MODE13_Pos);

    while (1) {
        // Toggle PC13
        GPIOC->ODR ^= GPIO_ODR_OD13;
        delay(500000);
    }
}