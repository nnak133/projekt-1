#pragma once
#include "card.h"
#include "deck.h"

struct Game
{
    std::vector<Player> players;
    Deck deck;
    int  current;        // index hráče, který je na tahu
    bool multiplayer;    // true = před tahem ukázat obrazovku se jménem
    Suit activeSuit;     // platná barva (mění ji svršek)
    int  pendingSevens;  // kolik sedmiček je nahromaděno (0 = žádná)
    bool aceActive;      // true = další hráč stojí
};

void setupGame(Game& g);                    // vytvořit + zamíchat balíček, rozdat 4 karty, otočit 1 kartu
int  runGame(Game& g);                      // hlavní smyčka hry, vrací index vítěze
void playTurn(Game& g);                     // jeden tah hráče g.current
void applyEffect(Game& g, Card c);          // efekt zahrané 7, esa nebo svrška
void nextPlayer(Game& g);                   // posune g.current na dalšího hráče
int  computerChooseCard(const Game& g, const Player& p);  // index náhodné povolené karty, -1 = líznout
bool hasWon(const Player& p);               // true, když hráč nemá žádné karty