/*
Filename:
score.h

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#ifndef SCORE_H
#define SCORE_H

#include "game.c"
#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"

void display_score();

void check_for_game_end(void);

#endif