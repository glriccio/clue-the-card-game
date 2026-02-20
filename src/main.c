// -----------------------------------------------------------------
// File:        main.c
// Created By:  Gabriel Riccio
// Last Edit:   02/19/2026
// This file serves as the main file for Clue: The Card Game
// -----------------------------------------------------------------

#include <stdint.h>

#include "functions.h"
#include "macros.h"
#include "graphx.h"


// -----------------------------------------------------------------
// Global Variables
// -----------------------------------------------------------------

// ----- Game Areas -----
struct Card deck[DECK_SIZE];
struct Card playStacks[NUM_STACKS][STACK_SIZE];
struct Card sidePiles[NUM_SIDE][SIDE_SIZE];
struct Card hand[HAND_SIZE];
struct Card clues[NUM_CLUES];
struct Card Murderer;


// ----- Card Locations -----
int murderer_loc[2] =     {136, 102};

int hand_loc[2] =         {2, 1};

int hand_pile_loc[2] =    {2, 179};

int clues_loc[4][2] = { {124, 166},
                        {44, 23},
                        {241, 166},
                        {161, 23} };

int side_pile_loc[2] =    {281, 10};

int stack_loc[8][2] = { {47, 141},
                        {86, 141},
                        {82, 1},
                        {123, 1},

                        {161,157},
                        {203, 157},
                        {198, 17},
                        {239, 17}};


// ----- Miscellaneous Variables -----
BOOL gameEnd = FALSE;
int numMoves = 0;
int updateDisplay = FALSE;


// ---------------------------------------------------------------------------------------------------------------------
// Main (Setup & Main While-loop)
// ---------------------------------------------------------------------------------------------------------------------
// ----- Main -----
int main() {
    gameSetup();
    initDisplay();

    for (int i = 0; i < NUM_STACKS; i++) {
        DrawStack(i);
    }
    for (int i = 0; i < NUM_SIDE; i++) {
        DrawSidePile(i);
    }

    while (!gameEnd) {
        if (updateDisplay) {
            gfx_SwapDraw();
            updateDisplay = FALSE;
        }

        const uint16_t key = getKey();
        parseInput(key);
    }

    gfx_End();
    return 0;
}