
#ifndef UI_H
#define UI_H

#include "card.h" 

/* Hlavní menu */
int showMenu(void);


int readNumber(int min, int max);


void readName(char* name, int maxLen);


const char* cardToText(Card c);

/* Výpis vrchní karty na stole a aktuálnì platné barvy */
void showTable(Card top, Suit activeSuit);

/* Výpis všech karet v ruce hráèe */
void showHand(const Player* p);

/* Výbìr karty z ruky hráèe: vrací index vybrané karty, nebo -1 pokud chce líznout/stát */
int chooseCard(const Player* p);

/* Výbìr nové platné barvy poté, co hráè zahraje svrška */
Suit chooseSuit(void);

/* Èekací obrazovka pøed tahem dalšího hráèe v režimu multiplayer */

void waitScreen(const char* name);

/* Výpis vyhlášení vítìze na konci hry */
void showWinner(const char* name);

#endif 
