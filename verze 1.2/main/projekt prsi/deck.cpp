#include <stdlib.h> 
#include "deck.h"   

/* balíček 32 karet (4 barvy x 8 hodnot) */
void createDeck(Deck* d)
{
    /* Vynulování počítadel  */
    d->drawCount = 0;
    d->discardCount = 0;

    /* Projdeme všechny 4 barvy (0 až 3) */
    for (int i = 0; i < 4; i++)
    {
        /* Projdeme všech 8 hodnot (0 až 7) */
        for (int j = 0; j < 8; j++)
        {
            Card k;
            k.suit = (Suit)i; /* Přetypování čísla na barvu */
            k.rank = (Rank)j; /* Přetypování čísla na hodnotu */

            /* vložení karty na konec balíčku */
            d->drawPile[d->drawCount] = k;
            d->drawCount++;
        }
    }
}

/* zamíchání balíčku*/
void shuffleDeck(Deck* d)
{
    Card pom; 

    /* od poslední karty v balíčku */
    for (int i = d->drawCount - 1; i > 0; i--)
    {
        
        int j = rand() % (i + 1);

        
        pom = d->drawPile[i];
        d->drawPile[i] = d->drawPile[j];
        d->drawPile[j] = pom;
    }
}

/* líznutí vrchní karty */
Card drawCard(Deck* d)
{
    /* když dojdou karty*/
    if (d->drawCount == 0)
    {
        
        if (d->discardCount <= 1) {
            Card prazdna = { SRDCE, SEDM };
            return prazdna;
        }

        
        Card vrchni = d->discardPile[d->discardCount - 1];

        /* další odchozené karty posuneme dolů */
        for (int i = d->discardCount - 2; i >= 0; i--)
        {
            d->drawPile[d->drawCount] = d->discardPile[i];
            d->drawCount++;
        }

        
        d->discardPile[0] = vrchni;
        d->discardCount = 1;

        /* zamíchání nového balíčku */
        shuffleDeck(d);
    }

    
    d->drawCount--;                  /* Snížíme počet karet (tím kartu z balíčku odebereme) */
    Card k = d->drawPile[d->drawCount]; /* Vezmeme kartu, která byla na vrcholu */
    return k;
}
