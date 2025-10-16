/*
Filename:
matrix.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117

Read header file for documentation.
*/


#include "matrix.h"


static uint8_t bitmap[] =
{
    0x00, 0x00, 0x00, 0x00, 0x00
};


void display_matrix_column(uint8_t row_pattern, uint8_t current_column)
{
    // find number of previous column
    uint8_t previous_column = current_column;
    if (previous_column == 0) {
        previous_column = NUM_COLS - 1;
    } else {
        previous_column -= 1;
    }
    pio_output_high(led_cols[previous_column]); // turn off previous column

    for (uint8_t current_row = 0; current_row < NUM_ROWS; current_row += 1) {
        // turn on relevant rows, off otherwise
        if ((row_pattern >> current_row) & 1) {
            pio_output_low(led_rows[current_row]);
        } else {
            pio_output_high(led_rows[current_row]);
        }
    }
    // turn on current column
    pio_output_low(led_cols[current_column]);
}


void refresh_matrix(void)
{
    static uint8_t current_column = 0; // static so can keep track of current column

    display_matrix_column(bitmap[current_column], current_column); // light up current column

    current_column += 1;

    // update current column to the next one, or loop to the first if already on the last
    if (current_column > (LEDMAT_COLS_NUM - 1))
    {
        current_column = 0;
    }
}


void draw_bitmap(Paddle_t* paddle1, Ball_t* ball)
{
    // reset bitmap
    bitmap[0] = 0x00;
    bitmap[1] = 0x00;
    bitmap[2] = 0x00;
    bitmap[3] = 0x00;
    bitmap[4] = 0x00;

    // draw paddle
    draw_paddles(paddle1);

    // only ball if in bounds
    if (ball->y != 0xFF) {
        draw_ball(ball);
    }
}


void draw_paddles(Paddle_t* paddle1)
{   
    // draw player 1 paddle
    bitmap[4] = 0b111 << (paddle1->x - 1);
}


void draw_ball(Ball_t* ball)
{
    // Draw ball
    if (ball->y <= Y_MAX && ball->x <= X_MAX) {
        bitmap[ball->y] = 0b1 << (6 - ball->x);
    }
}