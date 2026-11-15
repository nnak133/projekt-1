#pragma once
#ifndef UI_H
#define UI_H
#include "card.h"

// Výpis hlavního menu
void showMenu(void);

// Načtení volby uživatele
int getMenuChoice(void);

// Zadání počtu hráčů
int getPlayerCount(int min, int max);

// Zadání přezdívky
void getPlayerName(char name[], int size);

// Výpis jedné karty
void printCard(Card c);

// Výpis karet hráče
void printHand(Player p);

// Výběr karty z ruky
int chooseCard(Player p);

// Výběr nové barvy po svršku
Suit chooseSuit(void);

// Obrazovka před tahem hráče
void showPlayerTurn(Player p);

#endif
