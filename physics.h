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


typedef struct {
    uint8_t x;
    uint8_t y;
    uint8_t x_dir;
    uint8_t y_dir;
} Ball_t;


typedef struct {
    uint8_t y;
} Paddle_t;


uint8_t move_ball(Ball_t* ball, uint8_t paddle1_y, uint8_t paddle2_y);

void move_paddle(Paddle_t* paddle, uint8_t input);

Ball_t ball_init(uint8_t x, uint8_t y, uint8_t x_dir, uint8_t y_dir);

Paddle_t paddle_init(uint8_t y);

#endif // PHYSICS_H