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

/* Shows your score on the matrix using tinygl for a 2 second period */
void display_score(uint8_t* score);

/* checks the local and opponent score for game end and displays 'W' or 'L' if it has ended */
void check_for_game_end(uint8_t* our_points, uint8_t* their_points);

/* Shows a character on the matrix using tinygl for a 2 second period */
void display_character (char character);

#endif