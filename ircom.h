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
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"

uint8_t construct_message(Ball_t* ball, uint8_t scored);

void send_message_ball(Ball_t* ball);

void send_message_lost();

void receive_message(uint8_t message, Ball_t* ball);

#endif IRCOM_H
