/*
Filename:
ircom.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#include "ircom.h"

#define POS_MASK    0b00000111  // Mask for Bits 0, 1, 2          | 7 different x coords, 2 < log2(7) < 3
#define DIR_MASK    0b00011000  // Mask for Bits 3, 4 (Direction) | 3 different directions, 1 < log2(3) < 2
#define GAME_LOSS_FRAME  0b01100000  // Frame for a game loss

uint8_t construct_message_ball(Ball_t* ball) {
    uint8_t message = 0b00000000;

    message |= (ball->x & POS_MASK);
    if (ball->x_dir == LEFT) {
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
    ir_uart_putc(GAME_LOSS_FRAME);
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

    uint8_t x_val = message & POS_MASK;
    ball->x = 6 - x_val; // flipped because of mirrored positioning
    ball->y = 0;
    ball->y_dir = DOWN;
    uint8_t x_dir_val = (message & DIR_MASK) >> 3;
    if (x_dir_val == 0b01) {
        ball->x_dir = RIGHT;
    } else if (x_dir_val == 0b10) {
        ball->x_dir = LEFT;
    } else {
        ball->x_dir = STRAIGHT;
    }
}

