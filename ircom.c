/*
Filename:
ircom.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#include "ircom.h"

#define POS_MASK    0b00000111  // Mask for Bits 0, 1, 2
#define DIR_MASK    0b00001000  // Mask for Bit 3 (Direction)
#define SCORE_MASK  0b00010000  // Mask for Bit 4 (Scored Flag)

uint8_t construct_message(Ball_t* ball, uint8_t scored) {
    uint8_t message = 0;
    message |= (ball->x & 0b111);
    message |= (ball->x_dir & 0b1) << 3; 
    message |= (scored & 0b1) << 4; 
    return message;
}

void send_pong_message (Ball_t* ball, uint8_t scored)
{
    uint8_t message = construct_pong_message(ball, scored);
    ir_uart_putc((char)message);
}



void receive_message(uint8_t message, Ball_t* ball)
{
    uint8_t scored_flag = (message & SCORE_MASK) >> 4;
    ball -> x = message & POS_MASK;
    ball-> x_dir = (message & DIR_MASK) >> 3;

    if (scored_flag) 
    {
        score 
    } 

}

