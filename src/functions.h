// -----------------------------------------------------------------
// File:        Functions.h
// Created By:  Gabriel Riccio
// Last Edit:   02/12/2026
// This file holds function definitions
// -----------------------------------------------------------------
#pragma once
#include "macros.h"

#ifndef FUNCTIONS_H
#define FUNCTIONS_H


// Initialization Functions
// -----------------------------------------------------------------
void gameSetup(void);
void initDeck(void);
void initRand(void);
void faceCardsFirst(void);
void shuffleDeck(void);
void initDisplay(void);


// Gameplay Related Functions
// -----------------------------------------------------------------
void FlipCard(struct Card* c);
BOOL isFaceCard(struct Card c);
void parseInput(uint16_t input);


// LCD Related Functions
// -----------------------------------------------------------------
uint16_t getKey(void);
void DrawStack(int index);
void DrawSidePile(int index);
void DrawHand(void);
void DrawClue(int index);
void DrawMurderer(void);

void DrawCard(int x, int y, char rank, char suit);
void DrawSprite(char sprite, int x, int y);


#endif //FUNCTIONS_H