/*
Filename:
blueled.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117

Read header file for documentation.
*/


#include <avr/io.h>
#include "blueled.h"


void bled_init(void)
{
    DDRC |= (1 << 2);
}


void bled_on(void)
{
    PORTC |= (1 << 2);
}


void bled_off(void)
{
    PORTC &= ~(1 << 2);
}