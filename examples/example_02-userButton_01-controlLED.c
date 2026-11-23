/**
  *************************************************************************************************
  * @file       example_02-userButton_01-controlLED.c
  * @author     SPSE Havirov
  * @version    4.0.0
  * @date       28-October-2026
  * @history    See CHANGELOG.md
  * @brief      All LEDs light up while the button is held, otherwise they are off.
  *
  *************************************************************************************************
  * @attention
  *
  *   Button:
  *     NUCLEO + SPSE shield ...... button S1 on PC7, connected to GND
  *                                 -> needs the internal pull-up resistor
  *                                 LOG '0' = pressed, LOG '1' = released
  *     STM32F4-DISCOVERY ......... user button (blue) on PA0
  *                                 LOG '1' = pressed, LOG '0' = released
  *
  *   LEDs:
  *     NUCLEO-F411RE + shield .... D1-D8 = PB0, PB3, PB4, PB5, PB6, PB10, PC0, PC1 (active-high)
  *     NUCLEO-G071RB + shield .... D1-D8 = PB1, PB3, PB4, PB5, PB0, PB14, PB12, PB11 (active-high)
  *     STM32F4-DISCOVERY ......... PE12-PE15 (active-low)
  *
  *   The LEDs are stored in a table of (port, pin) pairs. Thanks to that, all
  *   of them can be switched in one for-loop instead of writing the same
  *   register operations eight times.
  *
  *   BSRR (Bit Set/Reset Register) is used to switch a single pin:
  *     writing 1 to bit n      (0-15)  -> pin n = LOG '1'
  *     writing 1 to bit n + 16 (16-31) -> pin n = LOG '0'
  *   Other pins are not affected, so no read-modify-write (|= / &=) is needed.
  *
  *************************************************************************************************
  * @copyright  Copyright SPSE Havirov (c) 2026 *
  ***********************************************
*/

#include "kit.h"                              // Kit header: MCU registers + pin map of the selected board.

/* ---- LED table ------------------------------------------------------------------------------ */

#if defined(STM32F407xx)
/* STM32F4-DISCOVERY: PE12-PE15, active-low */
#define LED_COUNT   4                         // Number of LEDs.
#define LED_ACTIVE  0                         // Logic level that turns the LED on.

static GPIO_TypeDef * const ledPort[LED_COUNT] = { GPIOE, GPIOE, GPIOE, GPIOE };   // Port of each LED.
static const uint8_t         ledPin [LED_COUNT] = {   12,    13,    14,    15  };   // Pin of each LED.

static void ledsInit(void) {                  // Sets all LED pins as outputs and turns the LEDs off.
  uint8_t i;
  RCC->AHB1ENR |= (1UL << 4);                 // Enable the clock for port E (PE).
  for (i = 0; i < LED_COUNT; i++) {
    ledPort[i]->MODER &= ~(3UL << ledPin[i]*2);   // Reset the pin mode.
    ledPort[i]->MODER |=  (1UL << ledPin[i]*2);   // Pin mode = OUTPUT.
    ledPort[i]->OTYPER&= ~(1UL << ledPin[i]);      // Output type = push-pull.
    ledPort[i]->BSRR   =  (1UL << ledPin[i]);      // LOG '1' = LED off (active-low).
  }
}

#else
/* NUCLEO + SPSE shield: D1-D8, active-high */
#define LED_COUNT   8                         // Number of LEDs.
#define LED_ACTIVE  1                         // Logic level that turns the LED on.

#if defined(STM32G071xx)
static GPIO_TypeDef * const ledPort[LED_COUNT] = {   // Port of each LED (index 0 = D1 ... 7 = D8).
  GPIOB, GPIOB, GPIOB, GPIOB, GPIOB, GPIOB, GPIOB, GPIOB
};
static const uint8_t ledPin[LED_COUNT] = { 1, 3, 4, 5, 0, 14, 12, 11 };   // Pin of each LED.
#else
static GPIO_TypeDef * const ledPort[LED_COUNT] = {   // Port of each LED (index 0 = D1 ... 7 = D8).
  GPIOB, GPIOB, GPIOB, GPIOB, GPIOB, GPIOB, GPIOC, GPIOC
};
static const uint8_t ledPin[LED_COUNT] = { 0, 3, 4, 5, 6, 10, 0, 1 };   // Pin of each LED.
#endif

static void ledsInit(void) {                  // Sets all LED pins as outputs and turns the LEDs off.
  uint8_t i, p;
#if defined(STM32G071xx)
  RCC->IOPENR  |= (1UL << 1);                 // Enable the clock for port B - G0 uses IOPENR instead of AHB1ENR.
#else
  RCC->AHB1ENR |= (1UL << 1) | (1UL << 2);   // Enable the clock for port B and port C.
#endif
  for (i = 0; i < LED_COUNT; i++) {
    p = ledPin[i];                            // Pin number of the current LED.
    ledPort[i]->MODER &= ~(3UL << p*2);       // Reset the pin mode.
    ledPort[i]->MODER |=  (1UL << p*2);       // Pin mode = OUTPUT.
    ledPort[i]->BSRR   =  (1UL << (p + 16)); // Reset bit (n + 16) -> LOG '0' = LED off.
  }
}
#endif

static void ledOn(uint8_t i) {                // Turns on LED number i (index into the table).
#if LED_ACTIVE
  ledPort[i]->BSRR = (1UL << ledPin[i]);      // Active-high: LOG '1' = on.
#else
  ledPort[i]->BSRR = (1UL << (ledPin[i] + 16));   // Active-low: LOG '0' = on.
#endif
}

static void ledOff(uint8_t i) {               // Turns off LED number i.
#if LED_ACTIVE
  ledPort[i]->BSRR = (1UL << (ledPin[i] + 16));   // Active-high: LOG '0' = off.
#else
  ledPort[i]->BSRR = (1UL << ledPin[i]);      // Active-low: LOG '1' = off.
#endif
}

/* ---- Button --------------------------------------------------------------------------------- */

#if defined(STM32F407xx)
  #define BTN_GPIO  GPIOA                     // Port of the button.
  #define BTN_PIN   0                         // Pin of the button (PA0).
  #define BTN_ON    1                         // Pressed = logic 1.
#else
  #define BTN_GPIO  GPIOC
  #define BTN_PIN   7                         // Shield button S1 (PC7).
  #define BTN_ON    0                         // Pressed = logic 0 (button connects the pin to GND).
#endif

int main(void) {
  uint8_t i;                                  // Loop counter for the LED table.

  ledsInit();                                 // 1. LED pins as outputs, all LEDs off.

#if defined(STM32F407xx)
  RCC->AHB1ENR |= (1UL << 0);                 // 2. Enable the clock for port A (PA).
#elif defined(STM32F411xE)
  RCC->AHB1ENR |= (1UL << 2);                 // 2. Enable the clock for port C (PC).
#elif defined(STM32G071xx)
  RCC->IOPENR  |= (1UL << 2);                 // 2. Enable the clock for port C (PC) - G0 uses IOPENR.
#endif
   BTN_GPIO->MODER &= ~(3UL << BTN_PIN*2);    // 3. Pin mode = INPUT (00).
#if !defined(STM32F407xx)
  BTN_GPIO->PUPDR &= ~(3UL << BTN_PIN*2);     //    Reset the pull-up/pull-down setting.
  BTN_GPIO->PUPDR |=  (1UL << BTN_PIN*2);     //    Pull-up (01) - S1 on PC7 switches to GND, released pin must read 1.
#endif

  while (1) {
    if (((BTN_GPIO->IDR >> BTN_PIN) & 1UL) == BTN_ON) {   // 4. Read the button: shift its bit to position 0 and mask it.
      for (i = 0; i < LED_COUNT; i++) ledOn(i);           //    Pressed -> all LEDs on.
    } else {
      for (i = 0; i < LED_COUNT; i++) ledOff(i);          //    Released -> all LEDs off.
    }
  }

  return 0;                                   // This line is never reached because of the endless loop above (see the compiler warning).
}
