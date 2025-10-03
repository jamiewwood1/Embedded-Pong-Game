/*
Filename:
display.h

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#ifndef DISPLAY_H
#define DISPLAY_H

#include "physics.h"
#include "system.h"
#include "pio.h"


static const uint8_t NUM_ROWS = 7;
static const uint8_t NUM_COLS = 5;


/** Define PIO pins driving LED matrix rows.  */
static const pio_t led_rows[] =
{
    LEDMAT_ROW1_PIO, LEDMAT_ROW2_PIO, LEDMAT_ROW3_PIO, 
    LEDMAT_ROW4_PIO, LEDMAT_ROW5_PIO, LEDMAT_ROW6_PIO,
    LEDMAT_ROW7_PIO
};


/** Define PIO pins driving LED matrix columns.  */
static const pio_t led_cols[] =
{
    LEDMAT_COL1_PIO, LEDMAT_COL2_PIO, LEDMAT_COL3_PIO,
    LEDMAT_COL4_PIO, LEDMAT_COL5_PIO
};


void display_init(uint16_t display_rate);

void display_column(uint8_t row_pattern, uint8_t current_column);

void refresh_matrix();

void draw_bitmap(Paddle_t* paddle1, Paddle_t* paddle2, Ball_t* ball);

void draw_paddles(Paddle_t* paddle1, Paddle_t* paddle2);

void draw_ball(Ball_t* ball);

#endif // DISPLAY_H