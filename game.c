/*
Filename:
game.c

Authors:
Jamie Wood      JWO107
Daniel Shelley  DSH117
*/

#include "system.h"
#include "pio.h"
#include "tinygl.h"
#include "pacer.h"

#include "display.h"


int main (void)
{
    system_init ();
    
    // Initialize LED Matrix
    for (uint8_t i = 0; i < NUM_ROWS; i += 1) {
        pio_config_set(rows[i], PIO_OUTPUT_HIGH);
    }
    for (uint8_t j = 0; j < NUM_COLS; j += 1) {
        pio_config_set(cols[j], PIO_OUTPUT_LOW);
    }

    while (1)
    {



    }
}
