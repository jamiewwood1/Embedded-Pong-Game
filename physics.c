/*
Filename:
physics.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#include "physics.h"

Ball_t move_ball(Ball_t ball) 
{
    if (ball.x_dir == 1) { // x_dir == 1 means moving to the right
        if (ball.x == 5) {
            ball.x = 4;
            ball.x_dir = 0
        } else {
            ball.x += 1;
        }
    } else {
        if (ball.x == 1) {
            ball.x = 2;
            ball.x_dir = 1;
        } else {
            ball.x -= 1;
        }
    }

    if (ball.y_dir == 1) { // inverted because of matrix axis, y_dir == 1 means moving upwards
        if (ball.y == 0) {
            ball.y = 1;
            ball.y_dir = 0
        } else {
            ball.y -= 1;
        }
    } else {
        if (ball.y == 4) {
            ball.y = 3;
            ball.y_dir = 1;
        } else {
            ball.y += 1;
        }
    }

    // TODO add in interaction with paddle (x direction changing currently assumes hitting a paddle)
}