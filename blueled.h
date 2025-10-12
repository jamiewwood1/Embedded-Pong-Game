/*
Filename:
blueled.h

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/


#ifndef BLUELED_H
#define BLUELED_H

#include "system.h"
#include "pio.h"

void bled_init(void);

void bled_on(void);

void bled_off(void);

#endif // BLUELED_H