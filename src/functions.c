// -----------------------------------------------------------------
// File:        Functions.c
// Created By:  Gabriel Riccio
// Last Edit:   02/19/2026
// This file hold helper functions for various purposes of the game
// -----------------------------------------------------------------

#include <ti/getkey.h>
#include <graphx.h>
#include "gfx/gfx.h"
#include <compression.h>
#include <string.h>
#include <sys/util.h>
#include <sys/rtc.h>

#include "functions.h"
#include "macros.h"


// ----- Extern Global Variables -----
extern struct Card deck[DECK_SIZE];
extern struct Card clues[NUM_CLUES];
extern struct Card Murderer;
extern struct Card playStacks[NUM_STACKS][STACK_SIZE];
extern struct Card hand[HAND_SIZE];
extern struct Card sidePiles[NUM_SIDE][SIDE_SIZE];


// -----------------------------------------------------------------
// Initialization Functions
// -----------------------------------------------------------------
// ----- calls all initialization functions -----
void gameSetup() {
    initDeck();
    initRand();
    shuffleDeck();
}

// ----- puts cards in the deck, in order -----
void initDeck() {
    int count = 0;
    for (int j = 0; j < NUM_SUITS; j++) {
        for (int k = 0; k < NUM_RANKS; k++) {
            deck[count].suit = j + CLUBS;
            deck[count].rank = k + ACE;
            deck[count].color = j + CLUBS & 1;
            count++;
        }
    }
}

// ----- initializes randomness using time -----
void initRand() {                                           // Separate from shuffle so it can be shuffled again
    srandom(rtc_Time());
}

// ----- puts the face cards first for sorting clues and murderer card -----
void faceCardsFirst() {
    int faceStackPtr = 0;
    int deckPtr = 0;
    struct Card temp;
    while (faceStackPtr < NUM_CLUES + 1) {
        if (isFaceCard(deck[deckPtr])) {
            temp = deck[deckPtr];
            deck[deckPtr] = deck[faceStackPtr++];
            deck[faceStackPtr] = temp;
        }
        deckPtr++;
    }
}

// ----- shuffles the cards in the deck and places on the field -----
void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE - 1; i++) {
        int j = randInt(0, i);
        struct Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
    faceCardsFirst();

    int count = 0;

    for (int i = 0; i < NUM_CLUES; i++) {
        clues[i] = deck[count++];
        clues[i].faceUp = FALSE;
        clues[i].location = CLUE;
        clues[i].index1 = i;
        clues[i].index2 = 0;
    }

    Murderer = deck[count++];
    Murderer.faceUp = FALSE;
    Murderer.location = MURDERER;
    Murderer.index1 = 0;
    Murderer.index2 = 0;

    for (int i = 0; i < NUM_STACKS; i++) {
        for (int j = 0; j < STACK_INIT; j++) {
            playStacks[i][j] = deck[count++];
            playStacks[i][j].faceUp = FALSE;
            playStacks[i][j].location = STACK;
            playStacks[i][j].index1 = i;
            playStacks[i][j].index2 = j;
        }
        playStacks[i][STACK_INIT - 1].faceUp = TRUE;

        for (int j = STACK_INIT; j < STACK_SIZE; j++) {
            playStacks[i][j].rank = 0;
        }
    }

    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[count++];
        hand[i].faceUp = TRUE;
        hand[i].location = HAND;
        hand[i].index1 = i;
        hand[i].index2 = 0;
    }

    for (int i = 0; i < NUM_SIDE; i++) {
        for (int j = 0; j < SIDE_SIZE; j++) {
            sidePiles[i][j].rank = 0;
        }
    }
}

// -----------------------------------------------------------------
// Gameplay Helper Functions
// -----------------------------------------------------------------
// ----- flips cards over -----
void FlipCard(struct Card* c) {
    c->faceUp = !c->faceUp;
}

// ----- returns 1 if card is a face card -----
BOOL isFaceCard(struct Card c) {
    if (c.rank == JACK || c.rank == QUEEN || c.rank == KING) {
        return TRUE;
    }
    return FALSE;
}


// -----------------------------------------------------------------
// LCD Helper Functions
// -----------------------------------------------------------------
// ----- blocks until and then reads key press -----
uint16_t getKey() {
    return os_GetKey();
}

// ----- helper function to draw cards with a single function call -----
void DrawCard(int x, int y, char rank, char suit) {
    if (rank == BACK) {
        DrawSprite(BACKGROUND, x, y);
        DrawSprite(BACK, x, y);
        return;
    }
    DrawSprite(BACKGROUND, x, y);
    DrawSprite(rank, x, y);
    DrawSprite(suit, x, y);
}

// ----- draws sprites with top left corner at coord: (x,y) -----
void DrawSprite(char sprite, int x, int y) {
    const gfx_rletsprite_t *sprite_ptr = NULL;
    switch (sprite) {
        case BOARD: {
            zx7_Decompress(gfx_vram, GameBoard_compressed);
            gfx_SwapDraw();
            return;
        }

        case BACKGROUND: sprite_ptr = Background;    break;
        case BACK:       sprite_ptr = BackDesign;    break;

        case CLUBS:      sprite_ptr = Clubs;         break;
        case DIAMONDS:   sprite_ptr = Diamonds;      break;
        case HEARTS:     sprite_ptr = Hearts;        break;
        case SPADES:     sprite_ptr = Spades;        break;

        case ACE:        sprite_ptr = Ace;           break;
        case TWO:        sprite_ptr = Two;           break;
        case THREE:      sprite_ptr = Three;         break;
        case FOUR:       sprite_ptr = Four;          break;
        case FIVE:       sprite_ptr = Five;          break;
        case SIX:        sprite_ptr = Six;           break;
        case SEVEN:      sprite_ptr = Seven;         break;
        case EIGHT:      sprite_ptr = Eight;         break;
        case NINE:       sprite_ptr = Nine;          break;
        case TEN:        sprite_ptr = Ten;           break;
        case JACK:       sprite_ptr = J;             break;
        case QUEEN:      sprite_ptr = Q;             break;
        case KING:       sprite_ptr = K;             break;

        default:
            return;
    }

    gfx_RLETSprite(sprite_ptr, x, y);
}
