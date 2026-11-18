#include <stdlib.h>
#include "deck.h"




void createDeck(Deck& d)             // vytvori 32 karet: 4 barvy x 8 hodnot
{                              // сброс карт
	d.drawPile.clear();        // колда
	d.discardPile.clear();     // откинутые

	for (int i = 0; i < 4; i++)          // масть
	{
		for  (int j = 0; j < 8; j++)     // значения
		{
			Card k;
			k.suit = (Suit)i;
			k.rank = (Rank)j;	
			d.drawPile.push_back(k);     // кладёт готовую карту в колоду
		}
	}
}


void shuffleDeck(Deck& d)         // algoritm Fisher-Yates
{
	Card pom;
	for (int i = (int)d.drawPile.size() - 1; i > 0; i--) 
	{
		int j = rand() % (i + 1);         // rand число от 0 до 32000

		pom = d.drawPile[i];
		d.drawPile[i] = d.drawPile[j];
		d.drawPile[j] = pom;
	}
}

Card drawCard(Deck& d)        // vezme vrchni kartu z balicku nebo doplni ho z odhazovaci hromadky
{
	

	if (d.drawPile.size() == 0)
	{
		Card vrchni = d.discardPile.back();
		for (int i = (int)d.discardPile.size() - 2; i >= 0; i--)
		{
			d.drawPile.push_back(d.discardPile[i]);        // кладем каждую карту в конец колоды
		}

		d.discardPile.clear();                             // очищаем колоду сброса что б не были в двух местах
		d.discardPile.push_back(vrchni);                   // возвращаем на стол верхнюю карту

		Card k = d.drawPile.back();
		d.drawPile.pop_back();
		return k;
	}
	Card k = d.drawPile.back();                            // взять верхнюю карту из колоды и отдать её тому, кто вызвал функцию
	d.drawPile.pop_back();
	return k;

} 
