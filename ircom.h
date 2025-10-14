/*
Filename:
ircom.h

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#ifndef IRCOM_H
#define IRCOM_H

#include "system.h"
#include "ir_uart.h"
#include "tinygl.h"
#include "physics.h"

#define POS_MASK    0b00000111  // Mask for Bits 0, 1, 2          | 7 different x coords, 2 < log2(7) < 3
#define DIR_MASK    0b00011000  // Mask for Bits 3, 4 (Direction) | 3 different directions, 1 < log2(3) < 2
#define GAME_LOSS_FRAME  0b11100000  // Frame for a game loss

/* Constructs and returns a packet that details the ball's x-position and x-direction. */
static uint8_t construct_message(Ball_t* ball);

/* Calls construct_message() and sends it to the IR emitter. */
void send_message_ball(Ball_t* ball);

/* Sends a GAME_LOSS_FRAME through the IR emitter. */
void send_message_loss(void);

/* Interprets a received IR packet, and adjust the ball's x-position and x-direction accordingly. */
void receive_message(uint8_t message, Ball_t* ball);

#endif // IRCOM_H
