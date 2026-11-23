/**
  *************************************************************************************************
  * @file       example_03-LCD_02-customChar.c
  * @author     SPSE Havirov
  * @version    4.0.0
  * @date       28-October-2026
  * @history    See CHANGELOG.md
  * @brief      Test program for displaying a custom character on an LCD with the HD44780 controller.
  *
  *************************************************************************************************
  * @attention
  *
  *   STM32F4-DISCOVERY only - the LCD is connected directly in 4-bit mode,
  *   see the driver "LCD.h" for the pins.
  *   For the NUCLEO boards with the SPSE shield (LCD over I2C) see
  *   example_03-LCD_I2C_01.c.
  *
  *   The HD44780 has 8 slots (0-7) in its CGRAM memory for user-defined
  *   characters. Each character is a 5x8 dot bitmap - 8 bytes, one per row,
  *   the lower 5 bits are the dots. Ready-made bitmaps are in
  *   "LCD_customChar_table.h".
  *
  *************************************************************************************************
  * @copyright  Copyright SPSE Havirov (c) 2026 *
  ***********************************************
*/

#include "kit.h"                              // Kit header: MCU registers + pin map of the selected board.

#define CLK_DIV   1000                        // SysTick period = 1 ms (see chrono.h).
#define STEP       500                        // Step in ms for delaying the program.

#define LCD_COLS   8                          // Number of columns of the LCD used.
#define LCD_ROWS   2                          // Number of rows of the LCD used.

#include "chrono.h"                           // Driver for timing (delay, SysTick handler).
#include "LCD.h"                              // Driver for the directly connected LCD.
#include "LCD_customChar_table.h"             // Table of custom character bitmaps.

int main(void) {
  SystemCoreClockUpdate();                    // Load the current core frequency into SystemCoreClock.
  SysTick_Config(SystemCoreClock / CLK_DIV);  // Start SysTick: interrupt every 1 ms.

  LCD_setup();                                // Initial LCD setup, required before any other LCD function.

  LCD_customChar_write(0, batteryFull);       // Store the new character in CGRAM slot 0.
  LCD_customChar_read(0);                     // Display the custom character from slot 0.

  while (1) { /* nothing to do */ }           // Stay here - the character remains on the display.

  return 0;                                   // This line is never reached because of the endless loop above (see the compiler warning).
}
