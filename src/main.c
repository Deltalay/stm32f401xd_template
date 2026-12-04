#include "stm32f401xc.h"
void uart_tramsit(const uint8_t *data, uint8_t len) {
  uint8_t i = 0;
  while (i < len) {
    while (!(USART1->SR & USART_SR_TXE)) {
      // Wait until transmit data register is empty
    }

    USART1->DR = *(data + i);
    i++;
  }
}

void swo_print(const uint8_t *str) {
  while (*str) {
    ITM_SendChar((uint32_t)(*str++));
  }
}
static volatile float fpu_sink = 0.0f;
void main(void) {
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
  RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
  RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

  GPIOB->MODER &= ~(GPIO_MODER_MODE6_Msk | GPIO_MODER_MODER5_Msk);

  GPIOB->MODER |= (2U << GPIO_MODER_MODE6_Pos) | (2U << GPIO_MODER_MODE5_Pos);

  GPIOB->OSPEEDR |= (3U << GPIO_OSPEEDR_OSPEED5_Pos);
  GPIOB->OSPEEDR |= (3U << GPIO_OSPEEDR_OSPEED6_Pos);

  GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD6_Msk | GPIO_PUPDR_PUPD5_Msk);
  GPIOB->PUPDR |= (1U << GPIO_PUPDR_PUPD6_Pos) | (1U << GPIO_PUPDR_PUPD5_Pos);
  GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL6_Msk);
  GPIOB->AFR[0] |= (7U << GPIO_AFRL_AFSEL6_Pos);
  GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL5_Msk);
  GPIOB->AFR[0] |= (2U << GPIO_AFRL_AFSEL5_Pos);
  USART1->CR1 &= ~(USART_CR1_OVER8 | USART_CR1_M | USART_CR1_PCE);
  USART1->CR2 &= ~(USART_CR2_STOP);
  USART1->BRR = 0x02D9;
  USART1->CR1 |= (USART_CR1_UE | USART_CR1_TE);
  TIM3->PSC = 1 - 1;
  TIM3->ARR = 65535 - 1;
  TIM3->CCR2 = 250;

  TIM3->CCMR1 &= ~TIM_CCMR1_OC2M_Msk;
  TIM3->CCMR1 |= (6U << TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;

  TIM3->CCER |= TIM_CCER_CC2E;
  TIM3->CR1 |= TIM_CR1_ARPE;
  TIM3->EGR |= TIM_EGR_UG;
  TIM3->CR1 |= TIM_CR1_CEN;
  const uint8_t *data = (const uint8_t *)"Hello\r\n";
  uart_tramsit(data, 7);
  uart_tramsit(data, 7);
  uart_tramsit(data, 7);

  uart_tramsit(data, 7);
  uint16_t i = 0;
  uint8_t direction = 0;
  while (1) {
    if (direction == 0) {
      i++;
    } else {
      i--;
    }
    if (i == 65535) {
      direction = 1;
      swo_print((const uint8_t *)"Peak\r\n");
    } else if (i == 0) {
      direction = 0;
      // swo_print((const uint8_t *)"Low\r\n");
    }

    TIM3->CCR2 = i;
    // For Uhh purpose?
    fpu_sink = 0.12343f / (153.21f / (direction + 1.3f)) * 12.3f / (i + 12.3f);
    fpu_sink = 0.12342f / (135.21f + direction) * 12.3f * i;
    fpu_sink = 0.1234f / (132.21f + direction) / 12.3f * (i + 122.234f);
    fpu_sink = 0.12313f / (1334.521f + direction) / 124.3f * (i + 121.3f);
    fpu_sink = 0.123233f / (133.21f + direction) / 12.3f * (i + 12.33432f);
    fpu_sink = 0.12f / (13.214f / (direction + 2.3f)) / 12.3f * (i + 3412.3f);
    fpu_sink = 1.122f / (13.214f + direction) / 12.3f * (i + 21312.3f);
  }
}
