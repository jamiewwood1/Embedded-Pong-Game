/*
Filename:
physics.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#include "physics.h"


void move_ball(Ball_t* ball, uint8_t paddle1_y, uint8_t paddle2_y)
{
    if(ball->x_dir == 1) { // right
        if((ball->x == 5) || ball->x == 6) { // hitting very edge is used in debugging
            if(ball->y == paddle2_y) {
                ball->y_dir = 1;
                ball->x_dir = 0;
                ball->x -= 1;
            } else if(ball->y == (paddle2_y + 1)){
                ball->y_dir = 0;
                ball->x_dir = 0;
                ball->x -= 1;
            } else {
                // ball->x += 1;
                ball->x_dir = 0; // debugging
                ball->x -= 1;    // debugging
            }
        } else {
            ball->x += 1;
        }
    } else if(ball->x_dir == 0) { // left
        if(ball->x == 1 || ball->x == 0) { // hitting very edge is used in debugging
            if(ball->y == paddle1_y) {
                ball->y_dir = 1;
                ball->x_dir = 1;
                ball->x += 1;
            } else if(ball->y == (paddle1_y + 1)) {
                ball->y_dir = 0;
                ball->x_dir = 1;
                ball->x += 1;
            } else {
                // ball->x -= 1;
                ball->x_dir = 1; // debugging
                ball->x += 1;    // debugging
            }
        } else {
            ball->x -= 1;
        }
    }

    if(ball->y_dir == 1) { // upwards
        if(ball->y == 0) {
            ball->y_dir = 0;
            ball->y += 1;
        } else {
            ball->y -= 1;
        }
    } else if(ball->y_dir == 0) { // downwards
        if(ball->y == 4) {
            ball->y_dir = 1;
            ball->y -= 1;
        } else {
            ball->y += 1;
        }
    }
}


void move_paddle(Paddle_t* paddle, uint8_t input)
{
    if((paddle->y > 0) && (input == NAVSWITCH_WEST)) {
        paddle->y -= 1;
    } else if((paddle->y < 3) && (input == NAVSWITCH_EAST)) {
        paddle->y += 1;
    }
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