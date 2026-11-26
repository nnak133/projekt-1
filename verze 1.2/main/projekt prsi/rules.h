
#ifndef RULES_H
#define RULES_H

#include <stdbool.h> 
#include "card.h"    

/* Kontrola, zda lze kartu 'c' zahrát na vrchní kartu 'top' za aktuálních pravidel */
bool canPlay(Card c, Card top, Suit activeSuit,
    int pendingSevens, bool aceActive);

/* Kontrola, zda hráč musí dobírat nebo stát (kvůli sedmičkám či esu) */
bool mustDraw(int pendingSevens, bool aceActive);

/* Určení celkového počtu karet k dobrání podle sedmiček */
int getDrawCount(int pendingSevens);

/* Kontrola, zda má karta speciální efekt (sedma, eso nebo svršek) */
bool isSpecialCard(Card c);

/* Kontrola, zda je hodnota barvy v platném rozsahu */
bool isValidSuit(Suit suit);

/* Kontrola, zda je hodnota karty v platném rozsahu */
bool isValidRank(Rank rank);


int computerChooseCard(const Player* p, Card top, Suit activeSuit,
    int pendingSevens, bool aceActive);

#endif 
