#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "rules.h"
#include "ui.h"

                 
int muzeLiznout(Deck& d)             // 1 = jde liznout, 0 = balicek je prazdny a na hromadce lezi jen vrchni karta
{
	if (d.drawPile.size() > 0 || d.discardPile.size() > 1)
	{
		return 1;
	}
	return 0;
}


void liznoutDoRuky(Game& g, Player& p)         // hrac si lizne jednu kartu, pokud je co lizat
{
	if (muzeLiznout(g.deck) == 1)
	{
		p.hand.push_back(drawCard(g.deck));
	}
}


                        //  funkce z game.h  
void setupGame(Game& g)
{
	createDeck(g.deck);
	shuffleDeck(g.deck);

	for (int i = 0; i < (int)g.players.size(); i++)
	{
		g.players[i].hand.clear();
	}

	for (int k = 0; k < 4; k++)
	{
		for (int i = 0; i < (int)g.players.size(); i++)
		{
			liznoutDoRuky(g, g.players[i]);
		}
	}

	g.deck.discardPile.push_back(drawCard(g.deck));		// otocena karta na stul

	g.current = 0;
	g.activeSuit = g.deck.discardPile.back().suit;
	g.pendingSevens = 0;
	g.aceActive = false;
}

int runGame(Game& g)
{
	while (true)
	{
		playTurn(g);

		if (hasWon(g.players[g.current]))
		{
			return g.current;
		}
		nextPlayer(g);
	}
}

void playTurn(Game& g)
{
	Player& p = g.players[g.current];
	Card top = g.deck.discardPile.back();
	int index;

	// 1) vyber karty
	if (p.isComputer)
	{
		index = computerChooseCard(p, top, g.activeSuit, g.pendingSevens, g.aceActive);
	}
	else
	{
		if (g.multiplayer)   
		{
			waitScreen(p.name);
		}

		showTable(top, g.activeSuit);
		if (g.pendingSevens > 0)
		{
			printf("Pozor, sedmicky! Zahraj sedmu, nebo 0 = liznout %d karet.\n", 2 * g.pendingSevens);
		}
		if (g.aceActive)
		{
			printf("Pozor, eso! Zahraj eso, nebo 0 = stojis.\n");
		}
		showHand(p);

		index = chooseCard(p);
		while (index != -1 && !canPlay(p.hand[index], top, g.activeSuit, g.pendingSevens, g.aceActive))
		{
			printf("Tuto kartu nelze zahrat.\n");
			index = chooseCard(p);
		}
	}

	
	if (index == -1)           // 2) hrac nehraje zadnou kartu
	{
		if (g.aceActive)
		{
			printf("%s stoji.\n", p.name.c_str());
			g.aceActive = false;
		}
		else if (g.pendingSevens > 0)
		{
			printf("%s si lize %d karet.\n", p.name.c_str(), 2 * g.pendingSevens);
			for (int i = 0; i < 2 * g.pendingSevens; i++)
			{
				liznoutDoRuky(g, p);
			}
			g.pendingSevens = 0;
		}
		else
		{
			printf("%s si lize kartu.\n", p.name.c_str());
			liznoutDoRuky(g, p);
		}
		return;
	}

	             // 3) hrac zahraje kartu
	Card c = p.hand[index];         
	p.hand.erase(p.hand.begin() + index);
	g.deck.discardPile.push_back(c);
	g.activeSuit = c.suit;

	printf("%s hraje: %s\n", p.name.c_str(), cardToText(c).c_str());

	applyEffect(g, c);
}

void applyEffect(Game& g, Card c)
{
	if (c.rank == sedm)
	{
		g.pendingSevens++;
	}
	else if (c.rank == eso)
	{
		g.aceActive = true;
	}
	else if (c.rank == svrsek)
	{
		if (g.players[g.current].isComputer)
		{
			g.activeSuit = (Suit)(rand() % 4);
		}
		else
		{
			g.activeSuit = chooseSuit();
		}
	}
}

void nextPlayer(Game& g)
{
	g.current = (g.current + 1) % (int)g.players.size();
}

bool hasWon(const Player& p)
{
	if (p.hand.size() == 0)
	{
		return true;
	}
	return false;
}