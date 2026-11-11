#pragma once
#include "card.h"

int  showMenu();                            // vrací 1 = single, 2 = multi, 3 = statistiky, 4 = konec
int  readNumber(int min, int max);          // čte číslo z rozsahu, při chybě se ptá znovu
std::string readName();                     // přečte přezdívku
std::string cardToText(Card c);             // např. "srdcová sedma"
void showTable(Card top, Suit activeSuit);  // vypíše vrchní kartu a platnou barvu
void showHand(const Player& p);             // vypíše karty s čísly 1, 2, 3...
int  chooseCard(const Player& p);           // index vybrané karty, -1 = líznout
Suit chooseSuit();                          // volba barvy po svršku
void waitScreen(const std::string& name);   // obrazovka jen se jménem, čeká na Enter
void showWinner(const std::string& name);