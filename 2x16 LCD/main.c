
#include <stdint.h>
#include "LCDstm32.h"

int main(void)
{
    LCD_Initialize();
    Display_On();
    Cursor_Off();
    delay(2000);

    while (1)
    {
        LCD_Print("STM32!", 0, 0);
        Blink_Cursor();
        delay(1000);
    }
}
