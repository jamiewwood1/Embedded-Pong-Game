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


typedef struct {
    uint8_t x;
    uint8_t y;
    uint8_t x_dir;
    uint8_t y_dir;
} Ball_t;


typedef struct {
    uint8_t y;
} Paddle_t;


void move_ball(Ball_t* ball);

Ball_t* ball_init(uint8_t x, uint8_t y, uint8_t x_dir, uint8_t y_dir);

Paddle_t* paddle_init(uint8_t y);

#endif // PHYSICS_H