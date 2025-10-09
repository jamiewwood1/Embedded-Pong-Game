/*
Filename:
ircom.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#include "ircom.h"

uint8_t send_message (Ball_t* ball) 
{
    uint8_t message = 0;
    if (scored) {
        message += 16 // 5th bit for scored
        return message
    }
    message += ball->x // 3 bits for position
    message += (ball->x_dir * 8) // 4th bit for direction
}