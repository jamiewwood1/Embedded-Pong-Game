/*
Filename:
score.h

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#ifndef SCORE_H
#define SCORE_H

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