/*
Filename:
blueled.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#include "blueled.h"


static void bled_init(void)
{
    DDRC |= (1 << 2);
}


static void bled_on(void)
{
    PORTC |= (1 << 2);
}


static void bled_off(void)
{
    PORTC &= ~(1 << 2);
}