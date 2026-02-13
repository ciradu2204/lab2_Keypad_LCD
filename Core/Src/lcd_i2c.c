/**
 * @file    lcd_i2c.c
 * @brief   16x2 LCD Driver via I2C (PCF8574 Backpack)
 * @date    February 2026
 *
 * How it works:
 *   The PCF8574 is an I2C-to-parallel converter. We send one byte
 *   over I2C, and the 8 bits appear on the PCF8574's output pins,
 *   which are wired to the LCD's control and data pins.
 *
 *   Each byte we send contains:
 *     Bit 7-4: LCD data (D7-D4) — the nibble to send
 *     Bit 3:   Backlight control (1=on, 0=off)
 *     Bit 2:   EN (Enable) — pulse this to latch data
 *     Bit 1:   RW (Read/Write) — always 0 (write only)
 *     Bit 0:   RS (Register Select) — 0=command, 1=data
 *
 *   To send one nibble, we:
 *     1. Send the byte with EN=1 (data + EN high)
 *     2. Send the byte with EN=0 (data + EN low = falling edge latches)
 */

#include "lcd_i2c.h"

/* ----- Private Variables ----- */
static I2C_HandleTypeDef *lcd_i2c = NULL;
static uint8_t lcd_backlight = LCD_BIT_BL;  /* Backlight ON by default */

/* ----- Private Helper Functions ----- */

/**
 * @brief  Send a single byte to the PCF8574 via I2C.
 */
static void LCD_I2C_Write(uint8_t data)
{
    HAL_I2C_Master_Transmit(lcd_i2c, LCD_I2C_ADDR, &data, 1, HAL_MAX_DELAY);
}

/**
 * @brief  Pulse the Enable pin via I2C.
 *         Send data with EN=1, small delay, then EN=0.
 */
static void LCD_PulseEnable(uint8_t data)
{
    /* EN high — LCD sees the data */
    LCD_I2C_Write(data | LCD_BIT_EN);
    HAL_Delay(1);

    /* EN low — falling edge latches the data into LCD */
    LCD_I2C_Write(data & ~LCD_BIT_EN);
    HAL_Delay(1);
}

/**
 * @brief  Send a 4-bit nibble to the LCD via I2C.
 * @param  nibble  The 4-bit value (in upper 4 bits of the byte)
 * @param  rs      Register Select: 0=command, 1=data
 */
static void LCD_SendNibble(uint8_t nibble, uint8_t rs)
{
    uint8_t data = nibble | lcd_backlight | (rs ? LCD_BIT_RS : 0);
    LCD_PulseEnable(data);
}

/**
 * @brief  Send a full byte to the LCD (as two nibbles).
 * @param  byte  The 8-bit value to send
 * @param  rs    Register Select: 0=command, 1=data
 */
static void LCD_SendByte(uint8_t byte, uint8_t rs)
{
    /* Send upper nibble (bits 7-4) — already in upper 4 bits */
    LCD_SendNibble(byte & 0xF0, rs);

    /* Send lower nibble (bits 3-0) — shift left to upper 4 bits */
    LCD_SendNibble((byte << 4) & 0xF0, rs);
}

/* ----- Public Functions ----- */

void LCD_Init(I2C_HandleTypeDef *hi2c)
{
    lcd_i2c = hi2c;

    /* Wait for LCD power-on (>40ms after VCC = 4.5V) */
    HAL_Delay(50);

    /* Start with backlight on, all pins low */
    LCD_I2C_Write(lcd_backlight);
    HAL_Delay(100);

    /*
     * HD44780 Initialization Sequence for 4-bit mode
     * (same sequence as parallel, but sent via I2C)
     */

    /* Send 0x03 three times to force 8-bit mode */
    LCD_SendNibble(0x30, 0);
    HAL_Delay(5);

    LCD_SendNibble(0x30, 0);
    HAL_Delay(5);

    LCD_SendNibble(0x30, 0);
    HAL_Delay(1);

    /* Switch to 4-bit mode */
    LCD_SendNibble(0x20, 0);
    HAL_Delay(1);

    /* Now in 4-bit mode — can send full bytes */

    /* Function Set: 4-bit, 2 lines, 5x8 font */
    LCD_SendCommand(LCD_CMD_FUNCTION_SET);

    /* Display OFF */
    LCD_SendCommand(LCD_CMD_DISPLAY_OFF);

    /* Clear Display */
    LCD_SendCommand(LCD_CMD_CLEAR);
    HAL_Delay(2);

    /* Entry Mode: cursor moves right, no shift */
    LCD_SendCommand(LCD_CMD_ENTRY_MODE);

    /* Display ON, cursor OFF, blink OFF */
    LCD_SendCommand(LCD_CMD_DISPLAY_ON);
}

void LCD_SendCommand(uint8_t cmd)
{
    LCD_SendByte(cmd, 0);  /* RS = 0 for command */
    HAL_Delay(2);
}

void LCD_SendData(uint8_t data)
{
    LCD_SendByte(data, 1);  /* RS = 1 for data */
    HAL_Delay(1);
}

void LCD_WriteChar(char ch)
{
    LCD_SendData((uint8_t)ch);
}

void LCD_WriteString(const char *str)
{
    while (*str) {
        LCD_WriteChar(*str);
        str++;
    }
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    if (row >= LCD_ROWS) row = LCD_ROWS - 1;
    if (col >= LCD_COLS) col = LCD_COLS - 1;

    uint8_t address = (row == 0) ? LCD_ROW0_ADDR : LCD_ROW1_ADDR;
    address += col;

    LCD_SendCommand(LCD_CMD_SET_CURSOR | address);
}

void LCD_Clear(void)
{
    LCD_SendCommand(LCD_CMD_CLEAR);
    HAL_Delay(2);
}

void LCD_Home(void)
{
    LCD_SendCommand(LCD_CMD_HOME);
    HAL_Delay(2);
}

void LCD_Backlight(uint8_t on)
{
    lcd_backlight = on ? LCD_BIT_BL : 0;
    LCD_I2C_Write(lcd_backlight);
}
