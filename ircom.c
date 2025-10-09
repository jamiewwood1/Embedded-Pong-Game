/*
Filename:
ircom.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#include "ircom.h"

uint8_t send_message (Ball_t* ball, uint8_t scored) 
{
    uint8_t message = 0;
    if (scored) {
        message += 16; // 5th bit for scored
        return message;
    }
    message += ball->x; // 3 bits for position
    message += (ball->x_dir * 8); // 4th bit for direction
}

recieve_message(uint8_t message)
{
    if (message >= 16) { // if scored
        score
    } else {
        if message >= 8 {
            x_dir = 1;
            message -= 8;
        }
        x_pos = message;
    }
}

