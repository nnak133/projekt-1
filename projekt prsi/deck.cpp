#include <stdlib.h>                              
#include "deck.h"

void createDeck(Deck* d)                // vytvori 32 karet: 4 barvy x 8 hodnot
{
    d->drawCount = 0;                               // сброс колоды
    d->discardCount = 0;                            // сброс зброшеных крт

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 8; j++)
        {

            Card k;
            k.suit = (Suit)i;
            k.rank = (Rank)j;

            d->drawPile[d->drawCount] = k;          // кладет готовую карту в колоду
            d->drawCount++;
        }
    }
}

void shuffleDeck(Deck* d)                // algoritm Fisher-Yates
{ 
    Card pom;

    for (int i = d->drawCount - 1; i > 0; i--)      // идет с последней карты к первой
    {
        int j = rand() % (i + 1);

        pom = d->drawPile[i];                       // меняем местами i и j
        d->drawPile[i] = d->drawPile[j];
        d->drawPile[j] = pom;
    }
}

Card drawCard(Deck* d)                    // vezme vrchni kartu z balicku, prazdny balicek doplni z odhazovaciho
{
    if (d->drawCount == 0)
    {
        if (d->discardCount <= 1)
        {
            Card prazdna = { SRDCE, SEDM };                 // без этой проверки ниже был бы выход за массив
            return prazdna;

        }

        Card vrchni = d->discardPile[d->discardCount - 1];

        for (int i = d->discardCount - 2; i >= 0; i--)       // переворачиваем стопку сброса
        {
            d->drawPile[d->drawCount] = d->discardPile[i];   // самая нижняя карта сброса окажется сверху
            d->drawCount++; 
        }

        d->discardPile[0] = vrchni;                          // оставляем верхнюю карту сброса на столе
        d->discardCount = 1;

     
    }

    d->drawCount--;
    Card k = d->drawPile[d->drawCount];             // берем её, в памяти она осталась, но счётчик её уже не учиытывает
    return k;
}
