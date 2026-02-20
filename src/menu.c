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

extern int updateDisplay;
extern struct Card playStacks[NUM_STACKS][STACK_SIZE];
extern int stack_loc[NUM_STACKS][2];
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
    int lastCardPtr = 0;
    while (playStacks[index][lastCardPtr].rank != 0 && lastCardPtr <= STACK_SIZE) {
        lastCardPtr++;
    }
    gfx_FillRectangle(stack_loc[index][X], stack_loc[index][Y],
        35, 97);
    for (int i = 0; i < lastCardPtr; i++) {
        DrawCard(stack_loc[index][X], stack_loc[index][Y] + i * VERT_OFFSET,
            playStacks[index][i].rank, playStacks[index][i].suit);
    }
}

void parseInput(const uint16_t input) {
    if (input == k_Clear) gameEnd = TRUE;
}

