#pragma once
#include "card.h"
#include <stdbool.h>

// Kontrola, zda lze zahrát kartu
bool canPlay(Card c, Card top, Suit activeSuit,
             int pendingSevens, bool aceActive);

// Kontrola, zda hráč musí dobírat
bool mustDraw(int pendingSevens, bool aceActive);

// Určení počtu karet k dobrání
int getDrawCount(int pendingSevens);

// Kontrola, zda je karta speciální
bool isSpecialCard(Card c);

// Kontrola platnosti barvy
bool isValidSuit(Suit suit);

// Kontrola platnosti hodnoty
bool isValidRank(Rank rank);

#endif
