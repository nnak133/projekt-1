#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "ui.h"
#include "stats.h"

void pripravSingleplayer(Game* g)            // clovek + 1 az 4 pocitace, clovek je vzdy prvni (zacina)
{
    g->multiplayer = false;
    g->playerCount = 0;                             // сброс игроков

    Player hrac;
    readName(hrac.name, MAX_NAME_LEN);
    hrac.isComputer = false;
    hrac.handCount = 0;

    g->players[g->playerCount] = hrac;              // человек под индексом 0, поэтому ходит первым
    g->playerCount++;

    printf("Pocet souperu:\n");
    int pocet = readNumber(1, 4);

    for (int i = 0; i < pocet; i++)
    {
        Player pocitac;
        snprintf(pocitac.name, MAX_NAME_LEN, "Pocitac %d", i + 1);   // имя "Pocitac 1", "Pocitac 2"...
        pocitac.isComputer = true;
        pocitac.handCount = 0;

        g->players[g->playerCount] = pocitac;
        g->playerCount++;
    }
}

void pripravMultiplayer(Game* g)             // 2 az 5 lidi u jednoho pocitace
{
    g->multiplayer = true;                          // перед каждым ходом будет экран с именем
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

void odehrajPartii(int volba)                 // jedna cela partie: hraci -> rozdani -> hra -> vitez -> statistiky
{
    Game g;                                          // новая игра при каждом вызове

    if (volba == 1)
    {
        pripravSingleplayer(&g);                     // & = передаём адрес чтобы функция заполнила именно эту g
    }
    else
    {
        pripravMultiplayer(&g);
    }

    setupGame(&g);
    int vitez = runGame(&g);

    showWinner(g.players[vitez].name);

    if (!g.players[vitez].isComputer)                 // победы компьютеров не записеваем
    {  
        addWin(g.players[vitez].name);
    }
}

int main(void)                                  // hlavni menu
{
    int volba = 0;

    srand((unsigned int)time(NULL));                  // только один раз за всю програму

    while (volba != 4)                          // 4 = konec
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
