// projekt prsi.cpp : Defines the entry point for the application.
//

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "projekt prsi.h"
#include "game.h"
#include "ui.h"
#include "status.h"

using namespace std;

// clovek + 1 az 4 pocitace, clovek je vzdy prvni (zacina)
void pripravSingleplayer(Game& g)
{
	g.multiplayer = false;

	Player hrac;
	printf("Zadej svou prezdivku: ");
	hrac.name = readName();
	hrac.isComputer = false;
	g.players.push_back(hrac);

	printf("Pocet souperu (1-4): ");
	int pocet = readNumber(1, 4);

	for (int i = 0; i < pocet; i++)
	{
		Player pocitac;
		pocitac.name = "Pocitac " + to_string(i + 1);
		pocitac.isComputer = true;
		g.players.push_back(pocitac);
	}
}

// 2 az 5 lidi u jednoho pocitace
void pripravMultiplayer(Game& g)
{
	g.multiplayer = true;

	printf("Pocet hracu (2-5): ");
	int pocet = readNumber(2, 5);

	for (int i = 0; i < pocet; i++)
	{
		Player hrac;
		printf("Prezdivka hrace %d: ", i + 1);
		hrac.name = readName();
		hrac.isComputer = false;
		g.players.push_back(hrac);
	}
}

// jedna cela partie: hraci -> rozdani -> hra -> vitez -> statistiky
void odehrajPartii(int volba)
{
	Game g;

	if (volba == 1)
	{
		pripravSingleplayer(g);
	}
	else
	{
		pripravMultiplayer(g);
	}

	setupGame(g);
	int vitez = runGame(g);

	showWinner(g.players[vitez].name);

	if (!g.players[vitez].isComputer)
	{
		addWin(g.players[vitez].name);
	}
}

int main()
{
	int volba = 0;

	srand(time(0));

	while (volba != 4)
	{
		volba = showMenu();

		if (volba == 1 || volba == 2)
		{
			odehrajPartii(volba);
		}
		else if (volba == 3)
		{
			showStats();
		}
	}

	printf("Konec hry.\n");
	return 0;
}
