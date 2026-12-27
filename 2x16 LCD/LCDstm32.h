#ifndef LCDstm32_H_
#define LCDstm32_H_

#include <stdint.h>

#define LCD_D4 (1U<<0) //PB0
#define LCD_D5 (1U<<1) //PB1
#define LCD_D6 (1U<<2) //PB2
#define LCD_D7 (1U<<3) //PB3
#define LCD_RS (1U<<5) //PB5
#define LCD_EN (1U<<4) //PB4

#define LCD_DATA ((LCD_D4) | (LCD_D5) | (LCD_D6) | (LCD_D7))
#define LCD_MASK ((LCD_DATA) | (LCD_RS) | (1U<<4))

/* GPIO Operations */
#define LowerNibble(x)  GPIOB_ODR = (GPIOB_ODR & 0xF0) + (x & 0x0F)

/* LCD Driver Function Prototypes */
void LCD_Initialize(void);
void LCD_Clear(void);
void LCD_Print(char* text, uint8_t column, uint8_t row);
void Display_On(void);
void Display_Off(void);
void Cursor_On(void);
void Cursor_Off(void);
void Blink_Cursor(void);

#endif /* LCDstm32_H_ */

