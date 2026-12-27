
/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Ruben Padilla
 * @brief          : Interrupt with button in bare c
 ******************************************************************************
 Code demonstrates an simple interrupt with a push of a button, STM32L476RG will be in sleep mode and the button will wake it up and print a phrase

 PIN PC0: Push Button (Pull Up Mode), Interrupt
 PIN PC1: LED
 ******************************************************************************
 */
#include <stdint.h>
#include <stdio.h>
//Base Addresses
#define 	RCC_BASE 		0x40021000UL
#define 	GPIOC_BASE 		0x48000800UL
#define 	EXTI_BASE 		0x40010400UL
#define 	SYSCFG_BASE 	0x40010000UL
//RCC Registers
#define 	RCC_AHB2ENR 	(*(volatile uint32_t *)(RCC_BASE + 0x4C))
#define 	RCC_APB2ENR 	(*(volatile uint32_t *)(RCC_BASE + 0x60))
//GPIOC Registers
#define 	GPIOC_MODER 	(*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define 	GPIOC_PUPDR 	(*(volatile uint32_t *)(GPIOC_BASE + 0x0C))
#define 	GPIOC_IDR 		(*(volatile uint32_t *)(GPIOC_BASE + 0x10))
#define 	GPIOC_ODR 		(*(volatile uint32_t *)(GPIOC_BASE + 0x14))
//SYSCFG Registers
#define SYSCFG_EXTICR1 		(*(volatile uint32_t *)(SYSCFG_BASE + 0x08))
//EXTI Registers
#define 	EXTI_IMR1 		(*(volatile uint32_t *)(EXTI_BASE + 0x00))
#define 	EXTI_EMR1 		(*(volatile uint32_t *)(EXTI_BASE + 0x04))
#define 	EXTI_RTSR1 		(*(volatile uint32_t *)(EXTI_BASE + 0x08))
#define 	EXTI_FTSR1 		(*(volatile uint32_t *)(EXTI_BASE + 0x0C))
#define 	EXTI_SWIER1 	(*(volatile uint32_t *)(EXTI_BASE + 0x10))
#define 	EXTI_PR1 		(*(volatile uint32_t *)(EXTI_BASE + 0x14))
//NVIC Registers
#define 	NVIC_ISER0 		(*(volatile uint32_t *)(0xE000E100UL))
#define 	NVIC_ICER0 		(*(volatile uint32_t *)(0xE000E180UL))
#define 	NVIC_IPR_BASE 	0xE000E400UL
#define 	NVIC_IPR(n) 	(*(volatile uint8_t *)(NVIC_IPR_BASE + (n)))

#define EXTI0_IRQ_NUMBER 6

//Delay ms
void delay_ms(uint32_t ms)
{
	for (uint32_t i = 0; i < ms * 4000; i++)
	{
		__asm__("nop");
	}
}
int main(void)
{
	 /* ========================= * Configure Clocks* ========================= */
	//Enable GPIOC Clock
	RCC_AHB2ENR |= (1U << 2);
	//Enable SYSCFG Clock
	RCC_APB2ENR |= (1U << 0); // <--low power mode

	 /* ========================= * Configure Output/LED PC1 = OUTPUT (LED)* ========================= */
	// Clear PC1 mode bits
	GPIOC_MODER &= ~(3U << (1 * 2));
	// Set PC1 to output mode (01)
	GPIOC_MODER |= (1U << (1 * 2));

	/* ========================= * Configure Input/Button PC0* ========================= */
	// Clear PC0 mode bits
	GPIOC_MODER &= ~(3U << (0 * 2));
	// Clear PC0 pull-up/pull-down bits
	GPIOC_PUPDR &= ~(3U << (0 * 2));
	// Set PC0 to pull-down (1U), pull-up (2U)
	GPIOC_PUPDR |= (1U << (0 * 2));

	 /* ========================= * Configure PC0/Button as Interrupt * ========================= */
	// Clear EXTI0 port selection
	SYSCFG_EXTICR1 &= ~(0xFU << 0);
	// Select Port C for EXTI0 Port C = 0010
	SYSCFG_EXTICR1 |= (0x2U << 0);

	 /* ========================= * Configure EXTI0 * ========================= */
	//Configure EXTI0, Unmask EXTI0
	 EXTI_IMR1 |= (1U << 0);
	 // Disable rising-edge trigger
	 EXTI_RTSR1 &= ~(1U << 0);
	 // Enable falling-edge trigger
	 EXTI_FTSR1 |= (1U << 0);
	 // Clear any existing pending interrupt
	 EXTI_PR1 = (1U << 0);

	 /* ========================= * Configure NVIC * ========================= */
	 // EXTI0 IRQ priority = 0
	 NVIC_IPR(EXTI0_IRQ_NUMBER) = 0;
	 // Enable EXTI0 interrupt in NVIC
	 NVIC_ISER0 |= (1U << EXTI0_IRQ_NUMBER);

	 while (1)
	 {
		 GPIOC_ODR |= (1U << 1);
		 __asm volatile ("wfi");
	 }
}
void EXTI0_IRQHandler(void)
{
    if (EXTI_PR1 & (1U << 0))
    {
        GPIOC_ODR ^= (1U << 1);// toggle
        delay_ms(20);
        // Clear EXTI0 pending flag
        EXTI_PR1 = (1U << 0);
    }
}
