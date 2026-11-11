#pragma once
#include "card.h"

struct Deck
{
    std::vector<Card> drawPile;    
    std::vector<Card> discardPile;
}

void createDeck(Deck& d);
void shuffleDeck(Deck& d);
Card drawCard(Deck& d);