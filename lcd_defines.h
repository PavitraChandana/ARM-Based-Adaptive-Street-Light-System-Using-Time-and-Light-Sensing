
#ifndef LCD_DEFINES_H              // Checks whether LCD_DEFINES_H is already defined.
#define LCD_DEFINES_H              // Defines LCD_DEFINES_H to prevent multiple inclusion.

/* LCD commands */

#define CLEAR_LCD            0x01  // Clears LCD display and returns cursor to home.
#define RET_CUR_HOME         0x02  // Returns cursor to first position.
#define SHIFT_CUR_RIGHT      0x06  // Moves cursor towards right.
#define SHIFT_CUR_LEFT       0x07  // Moves cursor towards left.
#define DSP_OFF              0x08  // Turns OFF LCD display.
#define DSP_ON_CUR_OFF       0x0c  // Turns ON display and turns OFF cursor.
#define DSP_ON_CUR_ON        0x0E  // Turns ON display and cursor.
#define DSP_ON_CUR_BLINK     0x0F  // Turns ON display with blinking cursor.
#define SHIFT_DISP_LEFT      0x10  // Shifts entire display towards left.
#define SHIFT_DISP_RIGHT     0x14  // Shifts entire display towards right.

/* LCD operating modes */

#define MODE_8BIT_1LINE      0x30  // Selects 8-bit mode with one display line.
#define MODE_4BIT_1LINE      0x20  // Selects 4-bit mode with one display line.
#define MODE_8BIT_2LINE      0x38  // Selects 8-bit mode with two display lines.
#define MODE_4BIT_2LINE      0x28  // Selects 4-bit mode with two display lines.

/* LCD cursor positioning */

#define GOTO_LINE1_POS0      0x80  // Moves cursor to first position of line 1.
#define GOTO_LINE2_POS0      0xC0  // Moves cursor to first position of line 2.
#define GOTO_LINE3_POS0      0x94  // Moves cursor to first position of line 3.
#define GOTO_LINE4_POS0      0xD4  // Moves cursor to first position of line 4.
#define GOTO_CGRAM_START     0x40  // Selects starting address of CGRAM.

/* LCD connection pins */

#define LCD_DATA             8     // LCD data pins D0-D7 connected to P0.8-P0.15.
#define LCD_RS               16    // LCD RS pin connected to P0.16.
#define LCD_RW               18    // LCD RW pin connected to P0.18.
#define LCD_EN               17    // LCD EN pin connected to P0.17.

#endif                             // Ends LCD_DEFINES_H include guard.

