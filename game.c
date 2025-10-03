/*
Filename:
game.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#include "system.h"
#include "pacer.h"
#include "display.h"
#include "physics.h"

#define PACER_RATE 500
#define DISPLAY_RATE 500 // for TinyGL and refresh rate
#define DRAW_RATE 100
#define GAME_RATE 50

int main (void)
{
    system_init();
    pacer_init(PACER_RATE);
    display_init(DISPLAY_RATE);

    uint8_t display_ticks = 0;
    uint8_t display_ratio = PACER_RATE / DISPLAY_RATE;

    uint8_t draw_ticks = 0;
    uint8_t draw_ratio = PACER_RATE / DRAW_RATE;

    uint8_t game_ticks = 0; // For game logic updates
    uint8_t game_ratio = PACER_RATE / GAME_RATE;

    Paddle_t pad_1 = paddle_init(0);
    Paddle_t pad_2 = paddle_init(3);
    Ball_t ball = ball_init(3, 3, 1, 1);

    while (1)
    {
        pacer_wait();
        
        // Increment ticks
        display_ticks += 1;
        draw_ticks += 1;
        game_ticks += 1;

        // only draw once all columns have displayed once
        if(draw_ticks >= draw_ratio) {
            draw_bitmap(&pad_1, &pad_2, &ball);
            draw_ticks = 0;
        }

        // display each column on each refresh
        if(display_ticks >= display_ratio) {
            refresh_matrix();
            display_ticks = 0;
        }

        // update game-logic
        if(game_ticks >= game_ratio) {
            // e.g read for navswitch input, change paddle position, update ball, transmit IR
            continue;
        }
    }
}
