/*
Filename:
physics.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#include "physics.h"

void move_ball(Ball_t* ball) 
{
    if (ball->x_dir == 1) { // x_dir == 1 means moving to the right
        if (ball->x == 5) {
            ball->x = 4;
            ball->x_dir = 0;
        } else {
            ball->x += 1;
        }
    } else {
        if (ball->x == 1) {
            ball->x = 2;
            ball->x_dir = 1;
        } else {
            ball->x -= 1;
        }
    }

    if (ball->y_dir == 1) { // inverted because of matrix axis, y_dir == 1 means moving upwards
        if (ball->y == 0) {
            ball->y = 1;
            ball->y_dir = 0;
        } else {
            ball->y -= 1;
        }
    } else {
        if (ball->y == 4) {
            ball->y = 3;
            ball->y_dir = 1;
        } else {
            ball->y += 1;
        }
    }

    // TODO add in interaction with paddle (x direction changing currently assumes hitting a paddle)
}


Ball_t ball_init(uint8_t x, uint8_t y, uint8_t x_dir, uint8_t y_dir)
{
    Ball_t ball = {.x = x, .y = y, .x_dir = x_dir, .y_dir = y_dir};

    return ball;
}


Paddle_t paddle_init(uint8_t y)
{
    Paddle_t paddle = {.y = y};

    return paddle;
}