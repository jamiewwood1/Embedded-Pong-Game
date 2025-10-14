/*
Filename:
control.h

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#ifndef CONTROL_H
#define CONTROL_H

#include "navswitch.h"

/* Fish for a navswitch input and returns it. Only returns a recently "initiated" input, i.e no held inputs. */
void receive_navswitch_input(uint8_t* input);

#endif // CONTROL_H