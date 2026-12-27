/*
 ******************************************************************************
 * @file           : main.c
 * @author         : Ruben Padilla
 * @brief          : Basic button input with LED output in bare c
 ******************************************************************************
 Code demonstrates an simple button in put that turn on a LED
 PC0: Push Button (Pull Down Mode)
 ******************************************************************************
 */

#include <stdint.h>
#include <stdio.h>

//STM32L46RG DATASHEET
#define RCC_BASE 		0x40021000UL
#define GPIOC_BASE		0x48000800UL

//STM32L46RG REFRENCE MANNUAL
#define RCC_AHB2ENR (*(volatile uint32_t *)(RCC_BASE + 0x4C))

#define GPIOC_MODER (*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define GPIOC_ODR   (*(volatile uint32_t *)(GPIOC_BASE + 0x14))
#define GPIOC_PUPDR (*(volatile uint32_t *)(GPIOC_BASE + 0x0C))
#define GPIOC_IDR   (*(volatile uint32_t *)(GPIOC_BASE + 0x10))

void delay_ms(uint32_t ms)
{
    for(uint32_t i = 0; i < ms * 4000; i++)
    {
        __asm__("nop");
    }
}
int main(void)
{
	// ENABLE GPIOC CLOCK
	RCC_AHB2ENR |= (1U << 2);

	//SET PC1 AS OUTPUT
	GPIOC_MODER &= ~(3U << (1 * 2));
	GPIOC_MODER |= (1U << (1 * 2));

	// SET PC0 AS INPUT
	GPIOC_MODER &= ~(3U << (0 * 2)); // INPUT
	GPIOC_PUPDR &= ~(3U << (0 * 2)); // CLEAR PIN  (0 * 2) = (PIN * BITS)
	GPIOC_PUPDR |= (2U << (0 * 2)); // PULL DOWN FOR PORT C.( 1U = 01 PULL UP, 2U = 10 PULL DOWN)

	while (1)
	{
		if(!(GPIOC_IDR & (1U << 0)))
		{
			GPIOC_ODR |= (1U << 1);
			delay_ms(100);
		}
		else
		{
			GPIOC_ODR &= ~(1U << 1);
		}


	}


}

