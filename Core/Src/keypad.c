/**
 * @file    keypad_int.c
 * @brief   4x4 Matrix Keypad Driver with External Interrupts
 * @date    February 2026
 *
 * Algorithm:
 *   IDLE STATE:
 *     - All rows are HIGH
 *     - Column pins wait for rising edge interrupt
 *     - CPU is free to do other work
 *
 *   KEY PRESS DETECTED (interrupt fires):
 *     - ISR sets key_pressed flag
 *     - Main loop calls Keypad_Scan()
 *     - Scan sets one row HIGH at a time, reads columns
 *     - Identifies exact key at (row, col) intersection
 *     - Returns the ASCII character
 *
 *   AFTER PROCESSING:
 *     - Call Keypad_EnableInterrupts()
 *     - All rows go HIGH again
 *     - Ready for next key press
 */

#include "keypad.h"

/* ----- Private Variables ----- */
static volatile uint8_t key_pressed = 0;

/* Row GPIO port/pin lookup tables */
static GPIO_TypeDef* const row_ports[KEYPAD_ROWS] = {
    KP_ROW1_PORT, KP_ROW2_PORT, KP_ROW3_PORT, KP_ROW4_PORT
};
static const uint16_t row_pins[KEYPAD_ROWS] = {
    KP_ROW1_PIN, KP_ROW2_PIN, KP_ROW3_PIN, KP_ROW4_PIN
};

/* Column GPIO port/pin lookup tables */
static GPIO_TypeDef* const col_ports[KEYPAD_COLS] = {
    KP_COL1_PORT, KP_COL2_PORT, KP_COL3_PORT, KP_COL4_PORT
};
static const uint16_t col_pins[KEYPAD_COLS] = {
    KP_COL1_PIN, KP_COL2_PIN, KP_COL3_PIN, KP_COL4_PIN
};

/**
 * Keymap — adjust this based on your keypad's actual layout.
 * You may need to rearrange after testing, just like we did before.
 */
static const char keymap[KEYPAD_ROWS][KEYPAD_COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

/* ----- Private Helper Functions ----- */

/**
 * @brief  Set all row pins LOW.
 */
static void Keypad_ResetRows(void)
{
    for (int i = 0; i < KEYPAD_ROWS; i++) {
        HAL_GPIO_WritePin(row_ports[i], row_pins[i], GPIO_PIN_RESET);
    }
}

/**
 * @brief  Set all row pins HIGH (idle state for interrupt detection).
 */
static void Keypad_SetAllRowsHigh(void)
{
    for (int i = 0; i < KEYPAD_ROWS; i++) {
        HAL_GPIO_WritePin(row_ports[i], row_pins[i], GPIO_PIN_SET);
    }
}

/**
 * @brief  Set a single row HIGH, all others LOW (for scanning).
 */
static void Keypad_SetRow(int row)
{
    Keypad_ResetRows();
    HAL_GPIO_WritePin(row_ports[row], row_pins[row], GPIO_PIN_SET);
}

/**
 * @brief  Read the state of a column pin.
 */
static GPIO_PinState Keypad_ReadCol(int col)
{
    return HAL_GPIO_ReadPin(col_ports[col], col_pins[col]);
}

/* ----- Public Functions ----- */

void Keypad_Init(void)
{
    /* Set all rows HIGH so any key press triggers a column interrupt */
    Keypad_SetAllRowsHigh();
    key_pressed = 0;
}

char Keypad_Scan(void)
{
    char key = KEYPAD_NO_KEY;

    for (int row = 0; row < KEYPAD_ROWS; row++) {
        /* Activate only this row */
        Keypad_SetRow(row);

        /* Small delay for signal to settle */
        HAL_Delay(1);

        /* Check each column */
        for (int col = 0; col < KEYPAD_COLS; col++) {
            if (Keypad_ReadCol(col) == GPIO_PIN_SET) {
                /* Debounce: wait and re-check */
                HAL_Delay(KEYPAD_DEBOUNCE_MS);

                if (Keypad_ReadCol(col) == GPIO_PIN_SET) {
                    key = keymap[row][col];
                }
            }
        }
    }

    /* Reset all rows before returning */
    Keypad_ResetRows();
    return key;
}

uint8_t Keypad_IsPressed(void)
{
    return key_pressed;
}

void Keypad_ClearFlag(void)
{
    key_pressed = 0;
}

void Keypad_EXTI_Callback(uint16_t GPIO_Pin)
{
    /* Check if the interrupt came from one of our column pins */
    if (GPIO_Pin == KP_COL1_PIN ||
        GPIO_Pin == KP_COL2_PIN ||
        GPIO_Pin == KP_COL3_PIN ||
        GPIO_Pin == KP_COL4_PIN)
    {
        key_pressed = 1;
    }
}

void Keypad_EnableInterrupts(void)
{
    /* Set all rows HIGH again so next key press triggers interrupt */
    Keypad_SetAllRowsHigh();
}
