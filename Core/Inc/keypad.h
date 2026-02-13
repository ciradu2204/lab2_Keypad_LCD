/**
 * @file    keypad_int.h
 * @brief   4x4 Matrix Keypad Driver with External Interrupts
 * @date    February 2026
 *
 * How interrupts work for the keypad:
 *   - All row pins are held HIGH by default
 *   - Column pins are configured as EXTI (rising edge, pull-down)
 *   - When a key is pressed, the column pin goes HIGH (rising edge)
 *   - This triggers an interrupt — the ISR sets a flag
 *   - Main loop sees the flag, scans to identify the exact key
 *   - After processing, rows go back HIGH and we wait for next interrupt
 *
 * Pin Configuration:
 *   Rows (outputs):   PC0, PC1, PC2, PC3
 *   Columns (EXTI):   PA8, PB4, PB5, PB10
 */

#ifndef INC_KEYPAD_INT_H_
#define INC_KEYPAD_INT_H_

#include "stm32f1xx_hal.h"

/* ----- Row Pin Definitions (Outputs) ----- */
#define KP_ROW1_PORT  GPIOC
#define KP_ROW1_PIN   GPIO_PIN_0
#define KP_ROW2_PORT  GPIOC
#define KP_ROW2_PIN   GPIO_PIN_1
#define KP_ROW3_PORT  GPIOC
#define KP_ROW3_PIN   GPIO_PIN_2
#define KP_ROW4_PORT  GPIOC
#define KP_ROW4_PIN   GPIO_PIN_3

/* ----- Column Pin Definitions (EXTI Inputs) ----- */
#define KP_COL1_PORT  GPIOA
#define KP_COL1_PIN   GPIO_PIN_8
#define KP_COL2_PORT  GPIOB
#define KP_COL2_PIN   GPIO_PIN_4
#define KP_COL3_PORT  GPIOB
#define KP_COL3_PIN   GPIO_PIN_5
#define KP_COL4_PORT  GPIOB
#define KP_COL4_PIN   GPIO_PIN_10

/* ----- Keypad Configuration ----- */
#define KEYPAD_ROWS         4
#define KEYPAD_COLS         4
#define KEYPAD_DEBOUNCE_MS  50
#define KEYPAD_NO_KEY       '\0'

/* ----- Function Prototypes ----- */

/**
 * @brief  Initialise the keypad with interrupts.
 *         Sets all rows HIGH so any key press triggers a column interrupt.
 */
void Keypad_Init(void);

/**
 * @brief  Scan the keypad to identify which key is pressed.
 *         Called from main loop when interrupt flag is set.
 * @return ASCII character of pressed key, or KEYPAD_NO_KEY if none
 */
char Keypad_Scan(void);

/**
 * @brief  Check if a key press interrupt has occurred.
 * @return 1 if a key was pressed, 0 otherwise
 */
uint8_t Keypad_IsPressed(void);

/**
 * @brief  Clear the key press flag after processing.
 */
void Keypad_ClearFlag(void);

/**
 * @brief  EXTI callback — call this from HAL_GPIO_EXTI_Callback.
 * @param  GPIO_Pin  The pin that triggered the interrupt
 */
void Keypad_EXTI_Callback(uint16_t GPIO_Pin);

/**
 * @brief  Re-enable keypad interrupts after scanning.
 *         Sets all rows HIGH again to detect next key press.
 */
void Keypad_EnableInterrupts(void);

#endif /* INC_KEYPAD_INT_H_ */
