/*
Filename:
physics.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117

Read header file for documentation.
*/


#include "physics.h"


uint8_t move_ball(Ball_t* ball, uint8_t paddle1_x, uint8_t* turn)
{
    uint8_t paddle_miss = 0; // 1 if ball misses paddle, 0 otherwise

    // UPDATE Y-COORDINATES
    if (*turn) {
        if (ball->y_dir == DOWN && (ball->y == Y_MAX - 1)) { // down
            if (ball->x == paddle1_x) { // straight ahead
                ball->x_dir = STRAIGHT;
                ball->y_dir = UP;
            } else if (ball->x == (paddle1_x + 1)) { // to right
                ball->x_dir = LEFT;
                ball->y_dir = UP;
            } else if (ball->x == (paddle1_x - 1)) {
                ball->x_dir = RIGHT;
                ball->y_dir = UP;
            }
        } else if (ball->y == Y_MAX) {
            paddle_miss = 1; // ball missed paddle
            return paddle_miss;
        } else if (ball->y_dir == UP && ball->y == Y_MIN) { // when hits ceiling
            ball->y = 0xFF;
            *turn = 0;
        }

        if ((ball->y_dir == UP) && (ball->y != 0xFF)) {
            ball->y -= 1;
        } else if (ball->y_dir == DOWN) {
            ball->y += 1;
        }


        // UPDATE X-COORDINATES
        if ((ball->x_dir == LEFT) && (ball->x <= X_MIN)) { // left
            ball->x_dir = RIGHT;
        } else if ((ball->x_dir == RIGHT) && (ball->x >= X_MAX)) { // right
            ball->x_dir = LEFT;
        } // Nothing needs to change if going straight

        if (ball->x_dir == LEFT) {
            ball->x -= 1;
        } else if (ball->x_dir == RIGHT) {
            ball->x += 1;
        }
    }

    return paddle_miss;
}


void move_paddle(Paddle_t* paddle, uint8_t input)
{
    if ((paddle->x > X_MIN+1) && (input == NAVSWITCH_NORTH)) {
        paddle->x -= 1; // shift paddle left
    } else if ((paddle->x < X_MAX-1) && (input == NAVSWITCH_SOUTH)) {
        paddle->x += 1; // shift paddle right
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


void ball_reset(Ball_t* ball)
{
    ball->x = MATRIX_MIDDLE_X; // X-axis centre
    ball->y = Y_MIN; // Top of Y-axis
    ball->x_dir = STRAIGHT;
    ball->y_dir = DOWN;
}