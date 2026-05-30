#ifndef LCD_LIBRARY_H
#define LCD_LIBRARY_H
#include <stdint.h>
#include <stdbool.h>

/**
* @brief It is useful to send a command with one operation
*        on several MCU pins. Bit in the flags represent corresponding pin:
*        Bit: 7   6   5   4   3   2   1   0
*        Pin: DB7 DB6 DB5 DB4 DB3 DB2 DB1 DB0
* @param flags - HIGH (1) or LOW (0) voltage for particular pin
*/
void LCD_run(uint8_t flags);

/**
 * @short To shift display or cursor with DDRAM write operation
 * @param is_increment - shifts to right if true and otherwise shifts to left
 * @param is_entire_display - decides, whether the entire display is shifting
 */
void LCD_set_entry_mode(bool is_increment, bool is_entire_display);

/**
 * @short To turn ON and OFF display, cursor and its blinking mode
 * @param display - false = OFF, true = ON
 * @param cursor  - false = OFF, true = ON
 * @param blink   - false = OFF, true = ON
 */
void LCD_turn_on_and_off(bool display, bool cursor, bool blink);

/**
 * @short To reset the display
 * @brief It does several things:
 *      1) clear the display data by writing 'space' code to all DDRAM addresses
 *      2) brings the cursor to the left edge of the first line
 *      3) makes entry mode 'increment'
 */
void LCD_clear(void);

/**
 * @short Returns cursor to the left edge of the first line
 * @brief It does not change DDRAM and symbols on the display.
 *        It returns display to original status, if it was shifted
 *        and returns cursor to its original site
 */
void LCD_return_cursor(void);

/**
 * @brief To shift cursor or the entire display, while staying
 *        in the SET MODE - check LCD_set_entry_mode(const bool, const bool) before
 * @param side - 'true' shifts right, 'false' shifts left
 * @param entire_display - 'true' shifts all the display, 'false' shifts only cursor
 */
void LCD_shift(bool side, bool entire_display);

/**
 * @short Changes settings of the display
 * @brief Changes several things:
 *        1) length for bus-mode with MPU
 *        2) changes display mode for lines
 *        3) changes font type
 * @param data_length 'true' is 8-bit mode, 'false' is 4-bit mode
 * @param line_number 'true' is 2-line mode, 'false' is 1-line mode
 * @param font_type 'true' is 5x11 dots mode, 'false' is 5x8 mode
 */
void LCD_set_function(
        bool data_length,
        bool line_number,
        bool font_type);

/**
 * @short Sets CGRAM address to AC TODO: AC...
 */
void LCD_set_CGRAM_address(void);

/**
 * @short Sets DDRAM address to AC TODO: what is AC!!!
 */
void LCD_set_DDRAM_address(void);


int8_t LCD_resize_matrix(int8_t height, int8_t width);


void LCD_connect_pins(
        int8_t db0,
        int8_t db1,
        int8_t db2,
        int8_t db3,
        int8_t db4,
        int8_t db5,
        int8_t db6,
        int8_t db7,
        int8_t RS,
        int8_t RW);


uint8_t LCD_move_cursor(int8_t side);


uint8_t LCD_move_cursor_to(int8_t row, int8_t col);


void select_symbol(char symbol);


#endif // LCD1602_LIBRARY_H
