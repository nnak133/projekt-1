
#ifndef DECK_H
#define DECK_H

#include "card.h"


typedef struct {
    Card drawPile[MAX_HAND_SIZE];     /* Dobírací balíèek */
    int drawCount;                    /* Aktuální poèet karet v dobíracím balíèku */

    Card discardPile[MAX_HAND_SIZE];  /* Odhazovací balíèek */
    int discardCount;                 /* Aktuální poèet karet v odhazovacím balíèku */
} Deck;

void createDeck(Deck* d);   /* Vytvoøí kompletní balíèek 32 karet */
void shuffleDeck(Deck* d);  /* Zamíchá karty v dobíracím balíèku */
Card drawCard(Deck* d);     /* Lízne vrchní kartu z dobíracího balíèku */

#endif 
