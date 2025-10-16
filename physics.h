/*
Filename:
physics.h

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#ifndef PHYSICS_H
#define PHYSICS_H

#include "system.h"
#include "timer.h"
#include "pacer.h"
#include "navswitch.h"

#define X_MIN 0
#define X_MAX 6
#define Y_MIN 0
#define Y_MAX 4
#define MATRIX_MIDDLE_X 3


typedef struct {
    uint8_t x;
    uint8_t y;
    uint8_t x_dir;
    uint8_t y_dir;
} Ball_t;


typedef struct {
    uint8_t x;
} Paddle_t;


typedef enum {
    LEFT = 0,
    RIGHT,
    STRAIGHT,
    UP,
    DOWN
} Direction_s;


/* Updates ball position based on ball & paddle positioning, orientation relative to each other,
   and based on the direction(s) the ball is traversing at. */
uint8_t move_ball(Ball_t* ball, uint8_t paddle1_x, uint8_t* turn);

/* Move the paddle according to the navswitch input. */
void move_paddle(Paddle_t* paddle, uint8_t input);

/* Initializes the ball object. */
Ball_t ball_init(uint8_t x, uint8_t y, Direction_s x_dir, Direction_s y_dir);

/* Initializes (your) paddle object. */
Paddle_t paddle_init(uint8_t x);

/* Resets the positioning, and velocity direction of the ball. */
void ball_reset(Ball_t* ball);

#endif // PHYSICS_H