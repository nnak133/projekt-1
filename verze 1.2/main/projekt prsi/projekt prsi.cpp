#include <stdio.h>
#include <stdlib.h>
#include <time.h>   
#include "game.h"
#include "ui.h"
#include "stats.h"

/*  člověk + 1 až 4 počítače */
void pripravSingleplayer(Game* g)
{
    g->multiplayer = false;
    g->playerCount = 0; 

    /* člověk */
    Player hrac;
    
    readName(hrac.name, MAX_NAME_LEN);
    hrac.isComputer = false;
    hrac.handCount = 0;

    /* Přidání hráče do pole hráčů  */
    g->players[g->playerCount] = hrac;
    g->playerCount++;

    printf("Pocet souperu:\n");
    int pocet = readNumber(1, 4);

    /* Vytvoření počítačových protihráčů */
    for (int i = 0; i < pocet; i++)
    {
        Player pocitac;
        snprintf(pocitac.name, MAX_NAME_LEN, "Pocitac %d", i + 1);
        pocitac.isComputer = true;
        pocitac.handCount = 0;

        g->players[g->playerCount] = pocitac;
        g->playerCount++;
    }
}

/* Příprava hry pro více hráčů: 2 až 5 lidí u jednoho počítače */
void pripravMultiplayer(Game* g)
{
    g->multiplayer = true;
    g->playerCount = 0; 

    printf("Pocet hracu:\n");
    int pocet = readNumber(2, 5);

    for (int i = 0; i < pocet; i++)
    {
        Player hrac;
        printf("Hrac %d\n", i + 1);
        readName(hrac.name, MAX_NAME_LEN);
        hrac.isComputer = false;
        hrac.handCount = 0;

        g->players[g->playerCount] = hrac;
        g->playerCount++;
    }
}


void odehrajPartii(int volba)
{
    Game g;

    
    if (volba == 1)
    {
        pripravSingleplayer(&g);
    }
    else
    {
        pripravMultiplayer(&g);
    }

    setupGame(&g);
    int vitez = runGame(&g);

    
    showWinner(g.players[vitez].name);

    if (!g.players[vitez].isComputer)
    {
        addWin(g.players[vitez].name);
    }
}

/* main*/
int main(void)
{
    int volba = 0;

    /* Inicializace generátoru náhodných čísel podle aktuálního času */
    srand((unsigned int)time(NULL));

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
