#include "library.h"

#define FIRST_COLUMN  0
#define LAST_COLUMN   15
#define FIRST_ROW     0
#define LAST_ROW      1
#define ROW_WIDTH     16


void LCD_run(const uint8_t flags)
{
        for (int i = 0; i < 8; i++) {
                const bool flag = (flags & (1 << i));
                writepin(port, LCD_DBpins[i], flag);
        }
}


void LCD_set_entry_mode(const bool is_increment, const bool is_entire_display)
{
        int8_t DBflags = 0b00000100;
        if (is_increment)
                DBflags |= (1 << 1);
        if (is_entire_display)
                DBflags |= (1 << 0);
        LCD_run(DBflags);
}


void LCD_turn_on_and_off(const bool display, const bool cursor, const bool blink)
{
        int8_t DBflags = 0b00001000;
        if (display)
                DBflags |= (1 << 2);
        if (cursor)
                DBflags |= (1 << 1);
        if (blink)
                DBflags |= (1 << 0);
        LCD_run(DBflags);
}


void LCD_clear(void)
{
        int8_t DBflags = 0b00000001;
        LCD_run(DBflags);
}


void LCD_return_cursor(void)
{
        int8_t DBflags = 0b00000010;
        LCD_run(DBflags);
}


void LCD_shift(const bool side, const bool entire_display)
{
        int8_t DBflags = 0b00010000;
        if (side)
                DBflags |= (1 << 2);
        if (entire_display)
                DBflags |= (1 << 3);
        LCD_run(DBflags);
}

volatile int8_t LCD_DBpins[0] = {0};
volatile int8_t LCD_RSpin  = 0;
volatile int8_t LCD_RWpin  = 0;
volatile int8_t LCD_width  = 0;
volatile int8_t LCD_height = 0;


void LCD_set_function(
        const bool data_length,
        const bool line_number,
        const bool font_type)
{
        int8_t flags = 0b00100000;
        if (data_length)
                flags |= (1 << 4);
        if (line_number)
                flags |= (1 << 3);
        if (font_type)
                flags |= (1 << 2);
        LCD_run(flags);
}


void LCD_set_CGRAM_address(void) {
        const uint8_t flags = 0b01000000;
        LCD_run(flags);
}


void LCD_set_DDRAM_address(void) {
        const uint8_t flags = 0b10000000;
        LCD_run(flags);
}


/**
 * @short Makes sizes of the current LCD (2004 or 1602)
 * @param height - height of the LCD (2 or 4)
 * @param width  - width of the LCD (16 or 20)
 * @return -1 (ERROR) if the sizes ARE NOT correct
 * @return 0 if there is NO error
 */
int8_t LCD_resize_matrix(const int8_t height, const int8_t width) {
        const bool LCD1602 = (width == 16 && height == 2);
        const bool LCD2004 = (width == 20 && height == 4);
        if (!(LCD1602 || LCD2004))
                return -1;
        LCD_width = width;
        LCD_height = height;
        return 0;
}

/**
 * @short Connects MCU pins with LCD pins
 * @param db0 ..db7 - MCU pins to connect with the LCD DB pins
 * @param RS - MCU pin to RS
 * @param RW - MCU pin to RW
 */
void LCD_connect_pins(
        const int8_t db0,
        const int8_t db1,
        const int8_t db2,
        const int8_t db3,
        const int8_t db4,
        const int8_t db5,
        const int8_t db6,
        const int8_t db7,
        const int8_t RS,
        const int8_t RW)
{
        LCD_DBpins[0] = db0;
        LCD_DBpins[1] = db1;
        LCD_DBpins[2] = db2;
        LCD_DBpins[3] = db3;
        LCD_DBpins[4] = db4;
        LCD_DBpins[5] = db5;
        LCD_DBpins[6] = db6;
        LCD_DBpins[7] = db7;
        LCD_RSpin = RS;
        LCD_RWpin = RW;
}

bool LCD_cursor_row = 0;
int8_t LCD_cursor_col = 0;

/**
 * @short to move cursor relatively to current position
 * @param side, side = 1 moves to right, side = -1 moves to left
 * @return -1 if there IS error
 * @return 0 if there IS NO error
 */
uint8_t LCD_move_cursor(const int8_t side) {
        // EntryModeSet()
        switch (side) {
        case 1:
                LCD_run(SHIFT_CURSOR_RIGHT);
                LCD_cursor_col++;
                if (LAST_COLUMN < LCD_cursor_col) {
                        LCD_cursor_col = 0;
                        LCD_cursor_row = !LCD_cursor_row;
                }
                break;
        case -1:
                LCD_run(SHIFT)
                LCD_run(SHIFT_CURSOR_LEFT);
                LCD_cursor_col--;
                if (LCD_cursor_col < 0) {
                        LCD_cursor_col = LAST_COLUMN;
                        LCD_cursor_row = !LCD_cursor_row;
                }
                break;
        default:
                return -1;
        }
        return 0;
}

/**
 * @short Useful to set an absolute position for cursor
 * @return -1 if the indexes are out of bounds
 */
uint8_t LCD_move_cursor_to(const int8_t row, const int8_t col)
{
        if (row < FIRST_ROW || LAST_ROW < row ||
                col < FIRST_COLUMN || LAST_COLUMN < col)
                return -1;

        const int8_t start = LCD_cursor_row * ROW_WIDTH + LCD_cursor_col;
        const int8_t end = row * ROW_WIDTH + col;
        int8_t wayforwards = end - start;
        if (wayforwards < 0)
                wayforwards = 2 * ROW_WIDTH - start + end;
        int8_t waybackwards = start - end;
        if (waybackwards < 0)
                waybackwards = start + 2 * ROW_WIDTH - end;

        if (wayforwards < waybackwards) {
                for (int i = 0; i < wayforwards; i++)
                        LCD_move_cursor(1);
        } else {
                for (int i = 0; i < waybackwards; i++)
                        LCD_move_cursor(-1);
        }

        return 0;
}

void select_symbol(const char symbol)
{
        LCD_DB_flags = symbol;
}