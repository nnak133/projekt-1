#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "rules.h"
#include "ui.h"

/*  vrací 1, pokud je z èeho lízat; 0, pokud došly karty */
int muzeLiznout(const Deck* d)
{
    
    if (d->drawCount > 0 || d->discardCount > 1)
    {
        return 1;
    }
    return 0;
}

/* hráè si lízne jednu kartu z balíèku do ruky */
void liznoutDoRuky(Game* g, Player* p)
{
    if (muzeLiznout(&g->deck) == 1)
    {
        /* Pøidání karty na konec pole v ruce hráèe */
        p->hand[p->handCount] = drawCard(&g->deck);
        p->handCount++;
    }
}

/* nová hra */
void setupGame(Game* g)
{
    
    createDeck(&g->deck);
    shuffleDeck(&g->deck);

    
    for (int i = 0; i < g->playerCount; i++)
    {
        g->players[i].handCount = 0;
    }

    /* Rozdání 4 karet kadému hráèi */
    for (int k = 0; k < 4; k++)
    {
        for (int i = 0; i < g->playerCount; i++)
        {
            liznoutDoRuky(g, &g->players[i]);
        }
    }

    /* Otoèení první karty z dobíracího balíèku*/
    g->deck.discardPile[g->deck.discardCount] = drawCard(&g->deck);
    g->deck.discardCount++;

    
    g->current = 0;
    g->activeSuit = g->deck.discardPile[g->deck.discardCount - 1].suit;
    g->pendingSevens = 0;
    g->aceActive = false;
}

/* samotná hra*/
int runGame(Game* g)
{
    while (true)
    {
        playTurn(g);

        
        if (hasWon(&g->players[g->current]))
        {
            return g->current;
        }
        nextPlayer(g);
    }
}

/* Provede jeden tah aktuálního hráèe */
void playTurn(Game* g)
{
    /* Ukazatel na hráèe, kterı je právì na tahu */
    Player* p = &g->players[g->current];

    /* Vrchní karta na stole */
    Card top = g->deck.discardPile[g->deck.discardCount - 1];
    int index;

    /* Vıbìr karty (poèítaè vs. èlovìk) */
    if (p->isComputer)
    {
        index = computerChooseCard(p, top, g->activeSuit, g->pendingSevens, g->aceActive);
    }
    else
    {
        if (g->multiplayer)
        {
            waitScreen(p->name); 
        }

        showTable(top, g->activeSuit);
        if (g->pendingSevens > 0)
        {
            printf("Pozor, sedmicky! Zahraj sedmu, nebo 0 = liznout %d karet.\n", 2 * g->pendingSevens);
        }
        if (g->aceActive)
        {
            printf("Pozor, eso! Zahraj eso, nebo 0 = stojis.\n");
        }
        showHand(p);

        index = chooseCard(p);
        while (index != -1 && !canPlay(p->hand[index], top, g->activeSuit, g->pendingSevens, g->aceActive))
        {
            printf("Tuto kartu nelze zahrat.\n");
            index = chooseCard(p);
        }
    }

    /* Hráè nehraje ádnou kartu (líe nebo stojí) */
    if (index == -1)
    {
        if (g->aceActive)
        {
            printf("%s stoji.\n", p->name);
            g->aceActive = false;
        }
        else if (g->pendingSevens > 0)
        {
            printf("%s si lize %d karet.\n", p->name, 2 * g->pendingSevens);
            for (int i = 0; i < 2 * g->pendingSevens; i++)
            {
                liznoutDoRuky(g, p);
            }
            g->pendingSevens = 0;
        }
        else
        {
            printf("%s si lize kartu.\n", p->name);
            liznoutDoRuky(g, p);
        }
        return;
    }

    /* Hráè zahraje vybranou kartu */
    Card c = p->hand[index];

    
    for (int i = index; i < p->handCount - 1; i++)
    {
        p->hand[i] = p->hand[i + 1];
    }
    p->handCount--; /* Snííme poèet karet v ruce */

    /* Poloení zahrané karty na stùl  */
    g->deck.discardPile[g->deck.discardCount] = c;
    g->deck.discardCount++;
    g->activeSuit = c.suit;

    /* Vıpis zahrané karty  */
    printf("%s hraje: %s\n", p->name, cardToText(c));

    applyEffect(g, c);
}

/* (sedmièka, eso, svršek) */
void applyEffect(Game* g, Card c)
{
    if (c.rank == SEDM)
    {
        g->pendingSevens++;
    }
    else if (c.rank == ESO)
    {
        g->aceActive = true;
    }
    else if (c.rank == SVRSEK)
    {
        if (g->players[g->current].isComputer)
        {
            g->activeSuit = (Suit)(rand() % 4);
        }
        else
        {
            g->activeSuit = chooseSuit();
        }
    }
}

/* Posune index aktuálního hráèe na dalšího v poøadí */
void nextPlayer(Game* g)
{
    g->current = (g->current + 1) % g->playerCount;
}

/* Vrací true, pokud hráè nemá v ruce ádné karty */
bool hasWon(const Player* p)
{
    if (p->handCount == 0)
    {
        return true;
    }
    return false;
}
