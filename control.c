/*
Filename:
control.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117

Read header file for documentation.
*/


#include "control.h"


void receive_navswitch_input(uint8_t* nav_input)
{
    navswitch_update();

    if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
        *nav_input = NAVSWITCH_NORTH;
    } else if (navswitch_push_event_p(NAVSWITCH_WEST)) {
        *nav_input = NAVSWITCH_WEST;
    } else if (navswitch_push_event_p(NAVSWITCH_EAST)) {
        *nav_input = NAVSWITCH_EAST;
    } else if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
        *nav_input = NAVSWITCH_SOUTH;
    } else if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
        *nav_input = NAVSWITCH_PUSH;
    } else {
        *nav_input = 0xFF;
    }
}