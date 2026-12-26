
/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Ruben Padilla
 * @brief          : UART 2
 ******************************************************************************
STM32L476RG

PA2: Tx
PA3: Rx
or USB, quick Tx test remove __asm volatile ("wfi"); and add uart2_send("hello"); in loop
send a string: uart2_send("hello");
 ******************************************************************************
 */
#include <stdint.h>
#include <stdio.h>
//Base Addresses
#define 	RCC_BASE 		0x40021000UL
#define 	USART2_BASE     0x40004400UL
#define 	GPIOA_BASE 		0x48000000UL
//RCC Registers
#define 	RCC_AHB2ENR 	(*(volatile uint32_t *)(RCC_BASE + 0x4C))
#define 	RCC_APB1RSTR1 	(*(volatile uint32_t *)(RCC_BASE + 0x38))
#define 	RCC_APB1ENR1 	(*(volatile uint32_t *)(RCC_BASE + 0x58))
//GPIOA Registers
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRL      (*(volatile uint32_t *)(GPIOA_BASE + 0x20))
// USART2 Registers
#define USART2_CR1      (*(volatile uint32_t *)(USART2_BASE + 0x00))
#define USART2_CR2      (*(volatile uint32_t *)(USART2_BASE + 0x04))
#define USART2_CR3      (*(volatile uint32_t *)(USART2_BASE + 0x08))
#define USART2_BRR      (*(volatile uint32_t *)(USART2_BASE + 0x0C))
#define USART2_ISR      (*(volatile uint32_t *)(USART2_BASE + 0x1C))
#define USART2_RDR      (*(volatile uint32_t *)(USART2_BASE + 0x24))
#define USART2_TDR      (*(volatile uint32_t *)(USART2_BASE + 0x28))

#define NVIC_ISER1      (*(volatile uint32_t *)(0xE000E104UL))
#define USART2_IRQn 38

volatile char buffer[32];
volatile uint8_t idx = 0;
volatile uint8_t receivedData = 0;

//Delay ms
void delay_ms(uint32_t ms)
{
	for (uint32_t i = 0; i < ms * 4000; i++)
	{
		__asm__("nop");
	}
}
void uart2_Tx(char c)
{
    while (!(USART2_ISR & (1U << 7)));
    USART2_TDR = c;
}
void uart2_send(const char *string)
{
    while (*string)
    {
        uart2_Tx(*string++);
    }
}
int main(void)
{
	//Enable GPIOC Clock
	RCC_AHB2ENR |= (1U << 0);

	//Enable UART Clock
	RCC_APB1ENR1 |= (1U << 17); // <--low power mode
	RCC_APB1RSTR1 |=  (1U << 17);   // assert reset
	RCC_APB1RSTR1 &= ~(1U << 17);   // release reset

	// Clear PA2/PA3 mode bits
	GPIOA_MODER &= ~((3U << (2*2)) | (3U << (3*2)));

	// Set PA2/PA3 to AF mode (10)
	GPIOA_MODER |=  ((2U << (2*2)) | (2U << (3*2)));

	// Select AF7 (USART2)
	GPIOA_AFRL &= ~((0xF << (2*4)) | (0xF << (3*4)));
	GPIOA_AFRL |=  ((7U << (2*4)) | (7U << (3*4)));

	USART2_BRR = 4000000 / 115200;   //  Clock/Baud Rate = BRR
	USART2_CR1 |= (1U << 2);          // RE (receiver enable)
	USART2_CR1 |= (1U << 3);   		  // TE (transmitter enable)
	USART2_CR1 |= (1U << 5);          // RXNEIE (interrupt enable)
	USART2_CR1 |= (1U << 0);          // UE (USART enable)

	NVIC_ISER1 |= (1U << (USART2_IRQn - 32));


	 while (1)
	 {
		 __asm volatile ("wfi");
	 }
}
void USART2_IRQHandler(void)
{
    if (USART2_ISR & (1U << 5))
    {
        char c = USART2_RDR;

        uart2_Tx(c);  // Echo received character
    }
}



