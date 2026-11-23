/**
  *************************************************************************************************
  * @file       example_03-LCD_01.c
  * @author     SPSE Havirov
  * @version    4.0.0
  * @date       28-October-2026
  * @history    See CHANGELOG.md
  * @brief      Test program for a directly connected LCD with the HD44780 controller.
  *
  *************************************************************************************************
  * @attention
  *
  *   STM32F4-DISCOVERY only - the LCD is connected directly in 4-bit mode,
  *   see the driver "LCD.h" for the pins.
  *   For the NUCLEO boards with the SPSE shield (LCD over I2C) see
  *   example_03-LCD_I2C_01.c.
  *
  *   The program cycles through the cursor modes, prints a character and
  *   two strings and then clears the display.
  *
  *************************************************************************************************
  * @copyright  Copyright SPSE Havirov (c) 2026 *
  ***********************************************
*/

#include "kit.h"                              // Kit header: MCU registers + pin map of the selected board.

#define CLK_DIV   1000                        // SysTick period = 1 ms (see chrono.h).
#define STEP      1000                        // Step in ms for delaying the program.

#define LCD_COLS  20                          // Number of columns of the LCD used.
#define LCD_ROWS  4                           // Number of rows of the LCD used.

#include "chrono.h"                           // Driver for timing (delay, SysTick handler).
#include "LCD.h"                              // Driver for the directly connected LCD.

int main(void) {
  SystemCoreClockUpdate();                    // Load the current core frequency into SystemCoreClock.
  SysTick_Config(SystemCoreClock / CLK_DIV);  // Start SysTick: interrupt every 1 ms.

  LCD_setup();                                // Initial LCD setup, required before any other LCD function.

  while (1) {
    LCD_set(LCD_CUR_ON);                      // Turn the cursor on.
    delay(STEP);                              // Delay the program.

    LCD_set(LCD_CUR_BLINK);                   // Turn cursor blinking on.
    delay(STEP * 2);

    LCD_set(LCD_CUR_NO_BLINK);                // Turn cursor blinking off.
    delay(STEP);

    LCD_set(LCD_CUR_OFF);                     // Turn the cursor off.
    delay(STEP);

    LCD_put('#');                             // Print one character.
    delay(STEP);

    LCD_set(LCD_LINE0);                       // Move the cursor to the beginning of row 0.
    LCD_print("Hello");                       // Print a string.
    delay(STEP);

    LCD_setCursor(1, 0);                      // Set the cursor position: row 1, column 0.
    LCD_print("World!");                      // Print a string.
    delay(STEP);

    LCD_clear();                              // Clear the display.
  }

  return 0;                                   // This line is never reached because of the endless loop above (see the compiler warning).
}
