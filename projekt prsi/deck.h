
#ifndef DECK_H
#define DECK_H

#include "card.h"


typedef struct {
    Card drawPile[MAX_HAND_SIZE];     // Dobírací balíček, vrchní karta = poslední prvek 
    int drawCount;                    // Aktuální počet karet v dobíracím balíčku 
    Card discardPile[MAX_HAND_SIZE];  // Odhazovací balíček, vrchní karta = poslední prvek 
    int discardCount;                 // Aktuální počet karet v odhazovacím balíčku 
} Deck;

void createDeck(Deck* d);   // Vytvoří kompletní balíček 32 karet 
void shuffleDeck(Deck* d);  // Zamíchá karty v dobíracím balíčku (Fisher-Yates) 
Card drawCard(Deck* d);     // Lízne vrchní kartu, prázdný balíček doplní z odhazovacího BEZ míchání. Volat jen když je co lízat (viz muzeLiznout v game.cpp) 

#endif       
