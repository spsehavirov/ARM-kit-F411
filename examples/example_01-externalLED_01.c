/**
  *************************************************************************************************
  * @file       example_01-externalLED_01.c
  * @author     SPSE Havirov
  * @version    4.0.0
  * @date       28-October-2026
  * @history    See CHANGELOG.md
  * @brief      Blinking an external LED in an endless loop (busy-loop delay).
  *
  *************************************************************************************************
  * @attention
  *
  *   LED used in this example:
  *     NUCLEO-F411RE + SPSE shield ... LED D1 on PB0
  *     NUCLEO-G071RB + SPSE shield ... LED D1 on PB1
  *     STM32F4-DISCOVERY ............. external LED on PE12
  *
  *   Shield LEDs (F411, G071) are active-high, the cathode is connected to GND:
  *     LOG '1' = LED on
  *     LOG '0' = LED off
  *
  *   External LEDs of the F407 kit are active-low, the anode is connected to 3.3 V:
  *     LOG '1' = LED off
  *     LOG '0' = LED on
  *
  *   The delay is made by cekej() - the CPU just counts in a loop, so the real
  *   blink time depends on the core clock. For an exact time in ms see
  *   example_01-externalLED_02-SysTick.c.
  *
  *************************************************************************************************
  * @copyright  Copyright SPSE Havirov (c) 2026 *
  ***********************************************
*/

#include "kit.h"                              // Kit header: MCU registers + pin map of the selected board.

#define STEP  500                             // Blink step (number of busy-loop cycles, not ms).

#if defined(STM32F407xx)                      // The board is chosen by the configuration in the toolbar.
  #define LED_GPIO  GPIOE                     // Port of the LED.
  #define LED       12                        // Pin number of the LED (PE12).
#elif defined(STM32F411xE)
  #define LED_GPIO  GPIOB
  #define LED       0                         // D1 on the shield (PB0).
#elif defined(STM32G071xx)
  #define LED_GPIO  GPIOB
  #define LED       1                         // D1 on the shield (PB1).
#endif

#include "chrono.h"                           // Driver for timing (cekej, delay).

volatile uint8_t out;                         // For Debug - watch it in the Logic Analyzer / Watch window.

int main(void) {
#if defined(STM32F407xx)
  RCC->AHB1ENR |= (1UL << 4);                 // 1. Enable the clock for port E (PE).
#elif defined(STM32F411xE)
  RCC->AHB1ENR |= (1UL << 1);                 // 1. Enable the clock for port B (PB).
#elif defined(STM32G071xx)
  RCC->IOPENR  |= (1UL << 1);                 // 1. Enable the clock for port B (PB) - G0 uses IOPENR instead of AHB1ENR.
#endif

  LED_GPIO->MODER &= ~(3UL << LED*2);         // 2. Reset the pin mode (2 bits per pin -> LED*2).
  LED_GPIO->MODER |=  (1UL << LED*2);         //    Set the pin mode to OUTPUT (01).

  while (1) {
    LED_GPIO->ODR |=  (1UL << LED);   out = 0xFF;   // 3. Logic 1: LED on (shield) / LED off (F407).
    cekej(STEP);                              //    Artificial delay of the program.
    LED_GPIO->ODR &= ~(1UL << LED);   out = 0x00;   // 4. Logic 0: LED off (shield) / LED on (F407).
    cekej(STEP);
  }

  return 0;                                   // This line is never reached because of the endless loop above (see the compiler warning).
}
