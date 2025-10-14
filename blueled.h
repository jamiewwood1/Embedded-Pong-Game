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

/* Initialize LED. */
void bled_init(void);

/* Turn LED on. */
void bled_on(void);

/* Turn LED off. */
void bled_off(void);

#endif // BLUELED_H