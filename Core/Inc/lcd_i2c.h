/**
 * @file    lcd_i2c.h
 * @brief   16x2 LCD Driver (HD44780) via I2C (PCF8574 Backpack)
 * @date    February 2026
 *
 * Pin Configuration:
 *   SDA → PB7 (I2C1)
 *   SCL → PB6 (I2C1)
 *
 * The PCF8574 I2C backpack maps its 8 bits to the LCD as:
 *   Bit 0 (P0) = RS   (Register Select)
 *   Bit 1 (P1) = RW   (Read/Write)
 *   Bit 2 (P2) = EN   (Enable)
 *   Bit 3 (P3) = BL   (Backlight)
 *   Bit 4 (P4) = D4
 *   Bit 5 (P5) = D5
 *   Bit 6 (P6) = D6
 *   Bit 7 (P7) = D7
 */

#ifndef INC_LCD_I2C_H_
#define INC_LCD_I2C_H_

#include "stm32f1xx_hal.h"

/* ----- I2C Configuration ----- */
#define LCD_I2C_ADDR      (0x27 << 1)  /* PCF8574 address (shifted for HAL) */
                                        /* Try 0x3F << 1 if 0x27 doesn't work */

/* ----- PCF8574 Bit Masks ----- */
#define LCD_BIT_RS        0x01  /* P0: Register Select */
#define LCD_BIT_RW        0x02  /* P1: Read/Write      */
#define LCD_BIT_EN        0x04  /* P2: Enable          */
#define LCD_BIT_BL        0x08  /* P3: Backlight       */

/* ----- HD44780 Command Constants ----- */
#define LCD_CMD_CLEAR           0x01
#define LCD_CMD_HOME            0x02
#define LCD_CMD_ENTRY_MODE      0x06
#define LCD_CMD_DISPLAY_ON      0x0C
#define LCD_CMD_DISPLAY_OFF     0x08
#define LCD_CMD_FUNCTION_SET    0x28  /* 4-bit, 2 lines, 5x8 font */
#define LCD_CMD_SET_CURSOR      0x80

/* ----- Display dimensions ----- */
#define LCD_COLS  16
#define LCD_ROWS  2

#define LCD_ROW0_ADDR  0x00
#define LCD_ROW1_ADDR  0x40

/* ----- Function Prototypes ----- */

void LCD_Init(I2C_HandleTypeDef *hi2c);
void LCD_SendCommand(uint8_t cmd);
void LCD_SendData(uint8_t data);
void LCD_WriteChar(char ch);
void LCD_WriteString(const char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Clear(void);
void LCD_Home(void);
void LCD_Backlight(uint8_t on);

#endif /* INC_LCD_I2C_H_ */
