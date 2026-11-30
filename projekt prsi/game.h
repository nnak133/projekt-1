
#ifndef GAME_H
#define GAME_H


#include "card.h"
#include "deck.h"


#define MAX_PLAYERS 5   /* 1 člověk + 4 počítače, nebo 5 lidí */


typedef struct {
    Player players[MAX_PLAYERS]; /* Pole hráčů ve hře */
    int    playerCount;          /* Aktuální počet hráčů v dané partii */
    Deck   deck;                 /* Dobírací a odhazovací balíček */
    int    current;              /* Index hráče, který je právě na tahu */
    bool   multiplayer;          /* true = před tahem ukázat obrazovku se jménem */
    Suit   activeSuit;           /* Aktuálně platná barva (mění ji svršek) */
    int    pendingSevens;        /* Počet nahromaděných sedmiček (0 = žádná) */
    bool   aceActive;            /* true = další hráč v pořadí stojí */
} Game;


void setupGame(Game* g);                    /* Vytvoří a zamíchá balíček, rozdá 4 karty a otočí 1 na stůl */
int  runGame(Game* g);                      /* Hlavní smyčka hry, vrací index vítěze */
void playTurn(Game* g);                     /* Provede jeden tah hráče g->current */
void applyEffect(Game* g, Card c);          /* Aplikuje speciální efekt karty (7, eso nebo svršek) */
void nextPlayer(Game* g);                   /* Posune g->current na dalšího hráče v pořadí */
bool hasWon(const Player* p);               /* Vrací true, pokud hráč nemá v ruce žádné karty */

#endif
