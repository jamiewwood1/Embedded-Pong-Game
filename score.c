/*
Filename:
score.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#include "score.h"

void display_score(char prefix, uint8_t score)
{
    char score_char = score + '0'; 
    char buffer[2];
    buffer[0] = score_char;
    buffer[1] = '\0';
    tinygl_text (buffer);
}

void check_for_game_end(void)
{
    if (local_score >= WINNING_SCORE || opponent_score >= WINNING_SCORE)
    {
       
        if (local_score > opponent_score) {
            display_character('W');
        } else {
            display_character('L');
        }
        
        local_score = 0;
        opponent_score = 0;
    }
}