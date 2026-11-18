#pragma once
#ifndef UI_H
#define UI_H
#include "card.h"

// Hlavni menu, vraci 1 = single, 2 = multi, 3 = statistiky, 4 = konec
int showMenu(void);

// Nacteni cisla z rozsahu, pri spatnem vstupu se pta znovu
int readNumber(int min, int max);

// Nacteni prezdivky
std::string readName(void);

// Prevedeni karty na text, napr. "srdcova sedma"
std::string cardToText(Card c);

// Vypis vrchni karty a aktivni barvy
void showTable(Card top, Suit activeSuit);

// Vypis karet hrace
void showHand(const Player& p);

// Vyber karty z ruky, vraci index karty, -1 = liznout
int chooseCard(const Player& p);

// Vyber nove barvy po svrskovi
Suit chooseSuit(void);

// Obrazovka pred tahem hrace (multi-player)
void waitScreen(const std::string& name);

// Vypis viteze
void showWinner(const std::string& name);

#endif
