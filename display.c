static const uint8_t NUM_ROWS = 7;
static const uint8_t NUM_COLS = 5;


/** Define PIO pins driving LED matrix rows.  */
static const pio_t rows[] =
{
    LEDMAT_ROW1_PIO, LEDMAT_ROW2_PIO, LEDMAT_ROW3_PIO, 
    LEDMAT_ROW4_PIO, LEDMAT_ROW5_PIO, LEDMAT_ROW6_PIO,
    LEDMAT_ROW7_PIO
};


/** Define PIO pins driving LED matrix columns.  */
static const pio_t cols[] =
{
    LEDMAT_COL1_PIO, LEDMAT_COL2_PIO, LEDMAT_COL3_PIO,
    LEDMAT_COL4_PIO, LEDMAT_COL5_PIO
};


static const uint8_t bitmap[] =
{
    0x00, 0x00, 0x00, 0x00, 0x00
};


static void display_column (uint8_t row_pattern, uint8_t current_column)
{
    uint8_t previous_column = current_column;
    if (previous_column == 0) {
        previous_column = NUM_COLS - 1;
    } else {
        previous_column -= 1;
    }
    pio_output_high(cols[previous_column]);

    for (uint8_t current_row = 0; current_row < NUM_ROWS; current_row += 1) {
        if ((row_pattern >> current_row) & 1) {
            pio_output_low(rows[current_row]);
        } else {
            pio_output_high(rows[current_row]);
        }
    }

    pio_output_low(cols[current_column]);
}


void refresh_matrix(uint8_t bitmap[]);
{
    static uint8_t current_column = 0;

    display_column(bitmap, current_column);

    current_column += 1;

    if (current_column > (LEDMAT_COLS_NUM - 1))
    {
        current_column = 0;
    }
}

// USE POINTERS
void draw_bitmap(paddle1, paddle2, ball)
{
    bitmap[0] = 0;
    bitmap[1] = 0;
    bitmap[2] = 0;
    bitmap[3] = 0;
    bitmap[4] = 0;

    draw_paddles(paddle1, paddle2);
    draw_ball(ball);
}


// CHANGE VARIABLE TYPE OF INPUTS
void draw_paddles(paddle1, paddle2)
{   
    // Player 1
    bitmap[paddle1.y] |= 0b01000000;
    bitmap[paddle1.y + 1] |= 0b01000000;

    // Player 2
    bitmap[paddle2.y] |= 0b00000001;
    bitmap[paddle2.y + 1] |= 0b00000001;
}


void draw_ball(ball)
{
    // Draw ball
    // 6 - x because 1 << 0 corresponds to right edge, and 1 << 6 corresponds to left edge
    bitmap[ball.y] |= 1 << (6 - ball.x);
}