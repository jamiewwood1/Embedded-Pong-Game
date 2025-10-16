/*
Filename:
ircom.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117

Read header file for documentation.
*/


#include "ircom.h"

uint8_t construct_message_ball(Ball_t* ball) {
    uint8_t message = 0b00000000; // packet is an 8-bit sequence

    message |= (ball->x & POS_MASK); // first 3 bits from the right of the 8 bit communicate x position
    if (ball->x_dir == LEFT) { // bits 4 and 5 for x direction
        message |= (1 << 3) & DIR_MASK; 
    } else if (ball->x_dir == RIGHT) {
        message |= (1 << 4) & DIR_MASK;
    }
    
    return message;
}

void send_message_ball(Ball_t* ball)
{
    uint8_t message = construct_message_ball(ball);
    ir_uart_putc(message);
}

void send_message_loss(void)
{
    ir_uart_putc(GAME_LOSS_FRAME); // final 3 bits for a loss frame
}



void receive_message(uint8_t message, Ball_t* ball)
{
    uint8_t x_val = message & POS_MASK;
    ball->x = 6 - x_val; // flipped because of mirrored positioning
    ball->y = 0;
    ball->y_dir = DOWN;
    uint8_t x_dir_val = (message & DIR_MASK) >> 3; // take x direction and bitshift into either 1 or 2 for easy comparisons
    
    // Assign x-direction
    if (x_dir_val == 0b01) {
        ball->x_dir = RIGHT;
    } else if (x_dir_val == 0b10) {
        ball->x_dir = LEFT;
    } else {
        ball->x_dir = STRAIGHT;
    }
}

