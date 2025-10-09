/*
Filename:
physics.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#include "physics.h"


void move_ball(Ball_t* ball, uint8_t paddle1_x)
{
    if(ball->y_dir == DOWN) { // down
        if(ball->y == 1 || ball->y == 0) { // hitting very edge is used in debugging
            if(ball->x == paddle1_x) { // straight ahead
                ball->x_dir = STRAIGHT;
                ball->y_dir = UP;
                ball->y += 1;
            } else if(ball->x == (paddle1_x + 1)) { // to right
                ball->x_dir = RIGHT;
                ball->y_dir = UP;
                ball->y += 1;
            } else if(ball->x == (paddle1_x - 1)) {
                ball->x_dir = LEFT;
                ball->y_dir = UP;
                ball->y += 1;
            }
        } else {
            ball->y -= 1;
        }
    }

    if(ball->x_dir == LEFT) { // left
        if(ball->x == X_MIN) {
            ball->x_dir = RIGHT;
            ball->x += 1;
        } else {
            ball->x -= 1;
        }
    } else if(ball->x_dir == RIGHT) { // right
        if(ball->x == X_MAX) {
            ball->x_dir = LEFT;
            ball->x -= 1;
        } else {
            ball->x += 1;
        }
    } // Nothing needs to change if going straight
}


void move_paddle(Paddle_t* paddle, uint8_t input)
{
    if((paddle->x > X_MIN) && (input == NAVSWITCH_NORTH)) {
        paddle->x -= 1;
    } else if((paddle->x < X_MAX) && (input == NAVSWITCH_SOUTH)) {
        paddle->x += 1;
    }
}


Ball_t ball_init(uint8_t x, uint8_t y, Direction_s x_dir, Direction_s y_dir)
{
    Ball_t ball = {.x = x, .y = y, .x_dir = x_dir, .y_dir = y_dir};

    return ball;
}


Paddle_t paddle_init(uint8_t x)
{
    Paddle_t paddle = {.x = x};

    return paddle;
}