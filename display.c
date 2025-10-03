/*
Filename:
display.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#include "display.h"


static uint8_t bitmap[] =
{
    0x00, 0x00, 0x00, 0x00, 0x00
};


void display_init(uint16_t display_rate)
{
    // Initialize LED Matrix
    for (uint8_t i = 0; i < NUM_ROWS; i += 1) {
        pio_config_set(led_rows[i], PIO_OUTPUT_HIGH);
    }
    for (uint8_t j = 0; j < NUM_COLS; j += 1) {
        pio_config_set(led_cols[j], PIO_OUTPUT_LOW);
    }
}


void display_column(uint8_t row_pattern, uint8_t current_column)
{
    uint8_t previous_column = current_column;
    if (previous_column == 0) {
        previous_column = NUM_COLS - 1;
    } else {
        previous_column -= 1;
    }
    pio_output_high(led_cols[previous_column]);

    for (uint8_t current_row = 0; current_row < NUM_ROWS; current_row += 1) {
        if ((row_pattern >> current_row) & 1) {
            pio_output_low(led_rows[current_row]);
        } else {
            pio_output_high(led_rows[current_row]);
        }
    }

    pio_output_low(led_cols[current_column]);
}


void refresh_matrix()
{
    static uint8_t current_column = 0;

    display_column(bitmap[current_column], current_column);

    current_column += 1;

    if (current_column > (LEDMAT_COLS_NUM - 1))
    {
        current_column = 0;
    }
}


void draw_bitmap(Paddle_t* paddle1, Paddle_t* paddle2, Ball_t* ball)
{
    bitmap[0] = 0x00;
    bitmap[1] = 0x00;
    bitmap[2] = 0x00;
    bitmap[3] = 0x00;
    bitmap[4] = 0x00;

    draw_paddles(paddle1, paddle2);
    draw_ball(ball);
}


void draw_paddles(Paddle_t* paddle1, Paddle_t* paddle2)
{   
    // Player 1
    bitmap[paddle1->y] |= 0b01000000;
    bitmap[paddle1->y + 1] |= 0b01000000;

    // Player 2
    bitmap[paddle2->y] |= 0b00000001;
    bitmap[paddle2->y + 1] |= 0b00000001;
}


void draw_ball(Ball_t* ball)
{
    // Draw ball
    // 6 - x because 1 << 0 corresponds to right edge, and 1 << 6 corresponds to left edge
    bitmap[ball->y] |= (1 << (6 - ball->x));
}