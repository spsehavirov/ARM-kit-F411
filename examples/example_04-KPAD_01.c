/**
  *************************************************************************************************
  * @file       example_04-KPAD_01.c
  * @author     SPSE Havirov
  * @version    4.0.0
  * @date       28-October-2026
  * @history    See CHANGELOG.md
  * @brief      Test program for a 3x4 or 4x4 matrix keypad - the pressed key is shown on the LCD.
  *
  *************************************************************************************************
  * @attention
  *
  *   Keypad connection:
  *     NUCLEO + SPSE shield ...... rows PA6, PA5, PA4, PA0; columns PA7, PA9, PA8, PA10
  *                                 (PA5 is shared with the on-board LED - it flashes while scanning)
  *     STM32F4-DISCOVERY ......... rows PD6-PD9; columns PD0-PD3
  *   See the driver "KPAD.h" (G071: "KPADg.h") and the board header for details.
  *
  *   LCD:
  *     NUCLEO + SPSE shield ...... LCD over I2C (see example_03-LCD_I2C_01.c)
  *     STM32F4-DISCOVERY ......... directly connected LCD (see example_03-LCD_01.c)
  *
  *   How the keypad is read: the driver drives one row at a time and reads
  *   the columns. A pressed key connects its row to its column, so the
  *   row/column pair tells which key it is. KPAD_KeyMap translates the
  *   pair to the character printed on the key.
  *
  *************************************************************************************************
  * @copyright  Copyright SPSE Havirov (c) 2026 *
  ***********************************************
*/

#include "kit.h"                              // Kit header: MCU registers + pin map of the selected board.

#define CLK_DIV   1000                        // SysTick period = 1 ms (see chrono.h).
#define STEP      1000                        // How long the key stays on the display, in ms.

#define LCD_COLS   20                         // Number of columns of the LCD used.
#define LCD_ROWS   4                          // Number of rows of the LCD used.
#define LCD_ADDR   0x4E                       // I2C address of the LCD (I2C LCD only).

#if defined(STM32F407xx)
  #define LCD_PARALLEL  1                     // 1 = directly connected LCD; 0 = I2C LCD.
#else
  #define LCD_PARALLEL  0                     // The shield uses the I2C LCD only.
#endif

#define KPAD_COLS  4                          // Number of keypad columns (3 for a 3x4 keypad).
#define KPAD_ROWS  4                          // Number of keypad rows.

static uint8_t KPAD_KeyMap[KPAD_ROWS][KPAD_COLS] = {   // Character of each key, [row][column] - default 4x4 layout.
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

#include "chrono.h"                           // Driver for timing (delay, SysTick handler).
#if LCD_PARALLEL
  #include "LCD.h"                            // Directly connected LCD.
#else
  #if defined(STM32G071xx)
    #include "LCD_I2Cg.h"                     // LCD over I2C - G071 version.
  #else
    #include "LCD_I2C.h"                      // LCD over I2C - F407 / F411 version.
  #endif
#endif
#if defined(STM32G071xx)
  #include "KPADg.h"                          // Keypad driver - G071 version.
#else
  #include "KPAD.h"                           // Keypad driver - F407 / F411 version.
#endif

int main(void) {
  uint8_t key;                                // The character of the pressed key.

  SystemCoreClockUpdate();                    // Load the current core frequency into SystemCoreClock.
  SysTick_Config(SystemCoreClock / CLK_DIV);  // Start SysTick: interrupt every 1 ms.

#if LCD_PARALLEL
  LCD_setup();                                // 1. Initial setup of the directly connected LCD.
#else
  I2C_GPIO_init();                            // 1. Initial setup of the I2C pins.
  I2C_init();                                 //    Initial setup of the I2C bus.
  delay(10);                                  //    Let the bus settle after power-up.
  {
    uint8_t n, ok = 0;
    for (n = 0; n < 5 && !ok; n++) {          //    Up to 5 attempts: wake up the bus and check the LCD responds.
      ok = I2C_probe(LCD_ADDR);
      if (!ok) delay(10);
    }
  }
  LCD_init();                                 //    Initial setup of the I2C LCD.
#endif
  KPAD_setup();                               // 2. Initial setup of the keypad pins, required before KPAD_getKey().

  while (1) {
    LCD_clear();                              // 3. Clear the display.
    LCD_setCursor(0, 0);                      //    Cursor to row 0, column 0.
    LCD_set(LCD_CUR_BLINK);                   //    Blinking cursor = "waiting for a key".

    do { key = KPAD_getKey(); } while (!key); // 4. Wait for a key: KPAD_getKey() returns 0 when no key is pressed,
                                              //    otherwise the character from KPAD_KeyMap.

    LCD_put(key);                             // 5. Print the character of the pressed key.
    LCD_set(LCD_CUR_OFF);                     //    Turn the cursor off.
    delay(STEP);                              //    Keep it on the display for a while.
  }

  return 0;                                   // This line is never reached because of the endless loop above (see the compiler warning).
}
