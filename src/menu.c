// -----------------------------------------------------------------
// File:        menu.c
// Created By:  Gabriel Riccio
// Last Edit:   02/19/2026
// This file serves as the main file for displaying menu info and storing input states
// -----------------------------------------------------------------

#include <stdint.h>
#include "graphx.h"
#include "gfx/gfx.h"
#include "ti/getkey.h"

#include "functions.h"
#include "macros.h"


extern struct Card playStacks[NUM_STACKS][STACK_SIZE];
extern struct Card sidePiles[NUM_SIDE][SIDE_SIZE];
extern int stack_loc[NUM_STACKS][2];
extern int side_pile_loc[2];

extern int updateDisplay;
extern BOOL gameEnd;

void initDisplay() {
    gfx_Begin();
    gfx_SetDrawBuffer();

    gfx_SetPalette(global_palette, sizeof_global_palette, 0);
    gfx_SetTransparentColor(0);

    DrawSprite(BOARD, 0, 0);
    // for (int i = 0; i < NUM_STACKS; i++) DrawStack(i);
    // for (int i = 0; i < NUM_SIDE; i++) DrawSidePile(i);
    // DrawHand();
    // for (int i = 0; i < NUM_CLUES; i++) DrawClue(i);
    // DrawMurderer();

    updateDisplay = TRUE;
}

void DrawStack(const int index) {
    updateDisplay = TRUE;

    int lastCardPtr = 0;
    while (playStacks[index][lastCardPtr].rank != 0 && lastCardPtr <= STACK_SIZE) {
        lastCardPtr++;
    }

    gfx_FillRectangle(stack_loc[index][X], stack_loc[index][Y],
        STACK_BACK_WIDTH, STACK_BACK_HEIGHT);

    if (lastCardPtr == 0) return;

    for (int i = 0; i < lastCardPtr; i++) {
        if (playStacks[index][i].faceUp == FALSE) {
            DrawCard(stack_loc[index][X], stack_loc[index][Y] + i * VERT_OFFSET,
                BACK, 0);
        } else {
            DrawCard(stack_loc[index][X], stack_loc[index][Y] + i * VERT_OFFSET,
                playStacks[index][i].rank, playStacks[index][i].suit);
        }
    }
}

void DrawSidePile(const int index) {
    updateDisplay = TRUE;

    int lastCardPtr = 0;
    while (sidePiles[index][lastCardPtr].rank != 0 && lastCardPtr <= SIDE_SIZE) {
        lastCardPtr++;
    }

    gfx_FillRectangle(side_pile_loc[X], side_pile_loc[Y] + SIDE_OFFSET * index,
        SIDE_BACK_WIDTH, SIDE_BACK_HEIGHT);

    if (lastCardPtr == 0) return;

    DrawSprite(BACKGROUND,side_pile_loc[X],
        side_pile_loc[Y] + SIDE_OFFSET * index);
    DrawCard(side_pile_loc[X] + TINY_OFFSET,
        side_pile_loc[Y] + SIDE_OFFSET * index - TINY_OFFSET,
        sidePiles[index][lastCardPtr].rank, sidePiles[index][lastCardPtr].suit);
}

void parseInput(const uint16_t input) {
    if (input == CLEAR) gameEnd = TRUE;
}

