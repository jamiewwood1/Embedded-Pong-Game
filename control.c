/*
Filename:
control.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117

Read header file for documentation.
*/


#include "control.h"


void receive_navswitch_input(uint8_t* input)
{
    navswitch_update();

    if(navswitch_push_event_p(NAVSWITCH_NORTH)) {
        *input = NAVSWITCH_NORTH;
    } else if(navswitch_push_event_p(NAVSWITCH_WEST)) {
        *input = NAVSWITCH_WEST;
    } else if(navswitch_push_event_p(NAVSWITCH_EAST)) {
        *input = NAVSWITCH_EAST;
    } else if(navswitch_push_event_p(NAVSWITCH_SOUTH)) {
        *input = NAVSWITCH_SOUTH;
    } else if(navswitch_push_event_p(NAVSWITCH_PUSH)) {
        *input = NAVSWITCH_PUSH;
    } else {
        *input = 0xFF;
    }
}