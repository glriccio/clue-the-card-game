// -----------------------------------------------------------------
// File:        Macros.h
// Created By:  Gabriel Riccio
// Last Edit:   02/16/2026
// This file stores relevant macros to increase readability
// -----------------------------------------------------------------

#ifndef MACROS_H
#define MACROS_H

// General Purpose Macros
// -----------------------------------------------------------------
// ----- General -----
#define FALSE        0  // Sets false status
#define TRUE         1  // Sets true status
typedef int BOOL;

// ----- Array Sizes -----
#define DECK_SIZE   52   // total cards in a standard deck
#define NUM_STACKS   8   // number of play stacks
#define STACK_SIZE  16   // cards per play stack
#define STACK_INIT   4   // initial size of the stacks before play
#define NUM_SIDE     4   // number of side piles
#define SIDE_SIZE   13   // max cards per side pile
#define HAND_SIZE   15   // number of cards in hand
#define NUM_CLUES    4   // number of clue cards
#define NUM_FACES    5   // number of clues (4) + murderer (1)

#define NUM_SUITS    4  // number of suits (clubs, diamonds, etc.)
#define NUM_RANKS   13  // number of ranks (A-K)

// ----- Miscellaneous -----
#define HIDDEN       0   // Indicates that a clue is hidden
#define REVEALED     1   // Indicates that a clue is revealed


// TI-84 Key Input Macros
// -----------------------------------------------------------------
// ----- directional -----
#define UP          k_up
#define DOWN        k_down
#define LEFT        k_left
#define RIGHT       k_right

// ----- general -----
#define CLEAR       k_Clear
#define ENTER       k_Enter


// Card Reference Macros
// -----------------------------------------------------------------
// ----- miscellaneous -----
#define BOARD       'Y'
#define BACKGROUND  'G'
#define BACK        'X'

// ----- card suits -----
#define CLUBS       'A'
#define DIAMONDS    'B'
#define HEARTS      'C'
#define SPADES      'D'

// ----- card ranks -----
#define ACE         1
#define TWO         2
#define THREE       3
#define FOUR        4
#define FIVE        5
#define SIX         6
#define SEVEN       7
#define EIGHT       8
#define NINE        9
#define TEN         10
#define JACK        11
#define QUEEN       12
#define KING        13

// ----- card locations -----
#define STACK       'S'
#define SIDE_PILE   'P'
#define HAND        'H'
#define CLUE        'C'
#define MURDERER    'M'

#define X           0
#define Y           1
#define VERT_OFFSET 16
#define TINY_OFFSET 2
#define SIDE_OFFSET 58

#define STACK_BACK_WIDTH    35
#define STACK_BACK_HEIGHT   97

#define SIDE_BACK_WIDTH     37
#define SIDE_BACK_HEIGHT    52

// ----- card structs -----
struct Card {
    char suit;                          // Holds the suit of the card
    char rank;                          // Holds the cards number (1, 5, T, Q, K)
    BOOL faceUp;                        // Indicates which side of the card is facing up

    int color;                          // Holds the color of the suit for quick reference
    char location;                      // Holds location (ex. Stack)
    char index1;                        // Holds first index (ex. Stack 4)
    char index2;                        // Holds the second index (ex. 2nd Card in Hand Pile)
};


#endif //MACROS_H
