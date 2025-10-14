/*
Filename:
matrix.h

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#ifndef MATRIX_H
#define MATRIX_H

#include "physics.h"
#include "system.h"
#include "pio.h"


static const uint8_t NUM_ROWS = 7;
static const uint8_t NUM_COLS = 5;


/* Define PIO pins driving LED matrix rows. */
static const pio_t led_rows[] =
{
    LEDMAT_ROW1_PIO, LEDMAT_ROW2_PIO, LEDMAT_ROW3_PIO, 
    LEDMAT_ROW4_PIO, LEDMAT_ROW5_PIO, LEDMAT_ROW6_PIO,
    LEDMAT_ROW7_PIO
};


/* Define PIO pins driving LED matrix columns. */
static const pio_t led_cols[] =
{
    LEDMAT_COL1_PIO, LEDMAT_COL2_PIO, LEDMAT_COL3_PIO,
    LEDMAT_COL4_PIO, LEDMAT_COL5_PIO
};

/* Displays a singular column according to the bitmap. */
static void display_matrix_column(uint8_t row_pattern, uint8_t current_column);

/* Calls display_matrix_column(), then increments the current column value for the next column. */
void refresh_matrix(void);

/* Draws the paddle and ball onto the bitmap. */
void draw_bitmap(Paddle_t* paddle1, Ball_t* ball);

/* Draws the paddle onto the 4th column bitmap. */
static void draw_paddles(Paddle_t* paddle1);

/* Draws the ball onto the bitmap corresponding to its position. */
static void draw_ball(Ball_t* ball);

#endif // MATRIX_H