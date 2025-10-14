/*
Filename:
score.h

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#ifndef SCORE_H
#define SCORE_H

#define PACER_RATE 500
#define SCORE_PERIOD 2000 

#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"

#define WINNING_SCORE 2

void display_score(uint8_t* score);

void check_for_game_end(uint8_t* our_points, uint8_t* their_points);

void display_character (char character);

#endif