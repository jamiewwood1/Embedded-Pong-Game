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
#define LOSS_FRAME  0b01110000

uint8_t construct_message_ball(Ball_t* ball) {
    uint8_t message = 0;
    message |= (ball->x & 0b111);
    message |= (ball->x_dir & 0b1) << 3; 
    return message;
}

void send_message_ball(Ball_t* ball)
{
    uint8_t message = construct_message_ball(ball);
    ir_uart_putc((char)message);
}

void send_message_loss()
{
    ir_uart_putc(LOSS_FRAME);
}



void receive_message(uint8_t message, Ball_t* ball)
{
    // if (message == LOSS_FRAME)
    // {
    //     if (score > 9)
    //     // Opponent sent loss frame -> you win
    //     // display_score
    //     return;
    // }

    ball->x = message & POS_MASK;
    ball->x_dir = (message & DIR_MASK) >> 3;
}

