/*
Filename:
score.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#include "score.h"

void display_score(uint8_t* score)
{
    char buffer[2];
    char score_char = (char)*score + '0'; 
    buffer[0] = score_char;
    buffer[1] = '\0';
    tinygl_text(buffer);
}

void display_character (char character)
{
    char buffer[2];
    buffer[0] = character;
    buffer[1] = '\0';
    tinygl_text (buffer);
}

void check_for_game_end(uint8_t* our_points, uint8_t* their_points)
{
    if (*our_points >= WINNING_SCORE)
    {
        display_character('W');
        *our_points = 0;
        *their_points = 0;
    } else if (*their_points >= WINNING_SCORE) {
        display_character('L');
        *our_points = 0;
        *their_points = 0;
    }
}