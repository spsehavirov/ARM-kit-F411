/**
  *************************************************************************************************
  * @file       example_03-LCD_I2C_01.c
  * @author     SPSE Havirov
  * @version    4.0.0
  * @date       28-October-2026
  * @history    See CHANGELOG.md
  * @brief      Test program for an LCD with the HD44780 controller connected over I2C
  *             (PCF8574 I/O expander on the back of the display).
  *
  *************************************************************************************************
  * @attention
  *
  *   I2C bus pins (I2C1):
  *     NUCLEO + SPSE shield ...... SCL = PB8 (D15), SDA = PB9 (D14)
  *     STM32F4-DISCOVERY ......... SCL = PB6, SDA = PB7
  *   See the driver "LCD_I2C.h" (G071: "LCD_I2Cg.h") for details.
  *
  *   LCD_ADDR is the 8-bit (write) address of the PCF8574:
  *     PCF8574  modules ... usually 0x4E (7-bit address 0x27)
  *     PCF8574A modules ... usually 0x7E (7-bit address 0x3F)
  *   If the display does not respond, check the address jumpers A0-A2 on the
  *   back of the module or scan the bus with I2C_probe() (example_05-HWtest_all.c
  *   prints all addresses found on the bus).
  *
  *************************************************************************************************
  * @copyright  Copyright SPSE Havirov (c) 2026 *
  ***********************************************
*/

#include "kit.h"                              // Kit header: MCU registers + pin map of the selected board.

#define CLK_DIV   1000                        // SysTick period = 1 ms (see chrono.h).
#define STEP      1000                        // Step in ms for delaying the program.

#define LCD_COLS   20                         // Number of columns of the LCD used.
#define LCD_ROWS   2                          // Number of rows of the LCD used.
#define LCD_ADDR   0x4E                       // I2C address of the LCD - check it for every module and change it if needed.

#include "chrono.h"                           // Driver for timing (delay, SysTick handler).
#if defined(STM32G071xx)
  #include "LCD_I2Cg.h"                       // LCD over I2C - G071 version (different I2C peripheral).
#else
  #include "LCD_I2C.h"                        // LCD over I2C - F407 / F411 version.
#endif

int main(void) {
  SystemCoreClockUpdate();                    // Load the current core frequency into SystemCoreClock.
  SysTick_Config(SystemCoreClock / CLK_DIV);  // Start SysTick: interrupt every 1 ms.
  uint8_t n, ok = 0;                          // n = attempt counter, ok = 1 when the LCD answered.

  I2C_GPIO_init();                            // Initial setup of the I2C pins (alternate function, open-drain).
  I2C_init();                                 // Initial setup of the I2C bus (clock, speed).
  delay(10);                                  // Let the bus settle after power-up.
  for (n = 0; n < 5 && !ok; n++) {            // Up to 5 attempts: wake up the bus and check the LCD responds.
    ok = I2C_probe(LCD_ADDR);                 // 1 = a device acknowledged on LCD_ADDR.
    if (!ok) delay(10);                       // No answer yet - wait and try again.
  }
  LCD_init();                                 // Initial LCD setup, required before any other LCD function.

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
