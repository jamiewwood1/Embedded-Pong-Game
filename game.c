/*
Filename:
game.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#include "system.h"
#include "pio.h"
#include "tinygl.h"
#include "pacer.h"
#include "display.h"
#include "physics.h"

#define PACER_RATE 500
#define DISPLAY_RATE 500 // for TinyGL and refresh rate
#define BITMAP_DRAW_RATE 100

int main (void)
{
    system_init();
    pacer_init(PACER_RATE);
    display_init(DISPLAY_RATE);

    uint8_t display_ticks = 0;
    uint8_t display_ratio = PACER_RATE / DISPLAY_RATE;

    uint8_t bitmap_ticks = 0;
    uint8_t bitmap_ratio = PACER_RATE / BITMAP_DRAW_RATE;

    Paddle_t* pad_1 = paddle_init(0);
    Paddle_t* pad_2 = paddle_init(0);
    Ball_t* ball = ball_init(1, 1);

    while (1)
    {
        pacer_wait();
        
        // Increment ticks
        display_ticks += 1;
        bitmap_ticks += 1;

        // only draw once all columns have displayed once
        if(bitmap_ticks >= bitmap_ratio) {
            draw_bitmap(pad_1, pad_2, ball);
            bitmap_ticks = 0;
        }

        // display each column on each refresh
        if(display_ticks >= display_ratio) {
            refresh_matrix()
            display_ticks = 0;
        }
    }
}
