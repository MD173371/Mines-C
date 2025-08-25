/*
FILE: random.c
AUTHOR: Michael Durkan
PURPOSE: Functions for random number generation
LASTMOD: 15/11/24 
*/

#include <stdlib.h>
#include <time.h>
#include "random.h"

// Seed random function with system time
void initRandom() {
    srand(time(NULL));
}

// Generate random number between low and high
int randBetween(int low_bound, int high_bound) {
    int number = -1;

    if ( low_bound <= high_bound ) {
        number = (rand() % (high_bound - low_bound + 1)) + low_bound;
    }

    return number;
}
