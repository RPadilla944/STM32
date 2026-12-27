#include "LCDstm32.h"
#include "stdint.h"
static void LCD_Toggle(void);
static void LCD_CMD(uint8_t cmd);
static void LCD_Write_Bits(uint8_t data);
void delay(volatile uint32_t d)
	{
	    while (d--)
	    {
	        __asm__("nop");
	    }
	}

void LCD_Initialize(void)
{
	// STM32L476RG Data sheet
	#define RCC_BASE        0x40021000UL
    #define GPIOB_BASE      0x48000400UL

	// STM32L476RG Reference Manual
	#define RCC_AHB2ENR     (*(volatile uint32_t *)(RCC_BASE  + 0x4C)) // Clock

	//Pins-B setup
	#define GPIOB_MODER     (*(volatile uint32_t *)(GPIOB_BASE + 0x00))
	#define GPIOB_ODR       (*(volatile uint32_t *)(GPIOB_BASE + 0x14))

//Data Pins
    // Enable clock, bit 0 = GPIOAEN bit 1 = GPIOBEN bit 2 = GPIOCEN
    RCC_AHB2ENR |= ((1U << 1)|(1U << 0)); //clock

    // D4: Set PB0 as output
    GPIOB_MODER &= ~(3U << (0 * 2));   // clear mode ( pin# * 2bits)
    GPIOB_MODER |=  (1U << (0 * 2));   // output mode
    // D5: Set PB1 as output
    GPIOB_MODER &= ~(3U << (1 * 2));   // clear mode ( pin# * 2bits)
    GPIOB_MODER |=  (1U << (1 * 2));   // output mode
    // D6: Set PB2 as output
    GPIOB_MODER &= ~(3U << (2 * 2));   // clear mode ( pin# * 2bits)
    GPIOB_MODER |=  (1U << (2 * 2));   // output mode
    // D7: Set PB3 as output
    GPIOB_MODER &= ~(3U << (3 * 2));   // clear mode  ( pin# * 2bits)
    GPIOB_MODER |=  (1U << (3 * 2));   // output mode

    // Register Enable: Set PB5 as output
    GPIOB_MODER &= ~(3U << (5 * 2));   // clear mode ( pin# * 2bits)
    GPIOB_MODER |=  (1U << (5 * 2));   // output mode
    // Enable: Set PB4 as output
    GPIOB_MODER &= ~(3U << (4 * 2));   // clear mode ( pin# * 2bits)
    GPIOB_MODER |=  (1U << (4 * 2));   // output mode

    RCC_AHB2ENR |= (1U<<4);

    // PB0–PB3, PB4, PB5 as outputs
    GPIOB_MODER &= ~(0x3F << (0 * 2));  // clear PB0–PB5
    GPIOB_MODER |=  (0x15 << (0 * 2));  // set PB0–PB5 as outputs

    delay(110);

    GPIOB_ODR = 0x03;

        for(int start=0; start <=3; start++)
        {
            LCD_Toggle();
            delay(5);
        }

        GPIOB_ODR = 0x02;
        LCD_Toggle();
        delay(5);

        int status_LCD[]={0x28, 0x08,0x01,0x06,0x0c};
        for (int i = 0; i < 5; i++)
        {
            LCD_CMD(status_LCD[i]);
        }
}
static void LCD_CMD(uint8_t cmd)
{
    GPIOB_ODR &= ~LCD_RS;
    LowerNibble(cmd >> 4);
    LCD_Toggle();
    LowerNibble(cmd);
    LCD_Toggle();
    delay(5);
}
static void LCD_Toggle(void)
{
    GPIOB_ODR |= LCD_EN;
    GPIOB_ODR &= ~LCD_EN;
}
static void LCD_Write_Bits(uint8_t data)
{
    GPIOB_ODR |= LCD_RS;
    LowerNibble(data >> 4);
    LCD_Toggle();
    LowerNibble(data);
    LCD_Toggle();
    delay(5);
}

void LCD_Print(char* text, uint8_t column, uint8_t row)
{
	uint32_t i=0 ;
	if(column < 16)
	{
	    column |= 0x80;          // Set the LCD for first line write
	    switch (row)
	    {
	        case 1:column |= 0x40;  break;// Set the LCD for second line write
	        case 2:column |= 0x60;  break;// Set the LCD for first line write revers
	        case 3:column |= 0x20;  break;// Set the LCD for second line write reverse
	    }
	    LCD_CMD(column);
	}
	while(text[i] != '\0')
	{
	    LCD_Write_Bits(text[i]);
	    i++;
	}
}

void LCD_Clear(void)
{
    LCD_CMD(0X01);
}
void Display_On(void)
{
    LCD_CMD(0X0C);
}
void Display_Off(void)
{
    LCD_CMD(0X08);
}
void Cursor_On(void)
{
    LCD_CMD(0X0E);
}
void Cursor_Off(void)
{
    LCD_CMD(0X0C);
}
void Blink_Cursor(void)
{
    LCD_CMD(0x0F);
}
