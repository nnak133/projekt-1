#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "rules.h"
#include "ui.h"

static bool muzeLiznout(const Deck* d)         // vraci true, kdyz je co liznout
{
    if (d->drawCount > 0 || d->discardCount > 1)    // в колоде есть карты или в сбросе есть что-то кроме верхней
    {
        return true;
    }
    return false;
}

static void liznoutDoRuky(Game* g, Player* p)   // hrac si lizne jednu kartu, pokud je co lizat
{
    if (muzeLiznout(&g->deck))
    {
        p->hand[p->handCount] = drawCard(&g->deck); // кладет карту в руку
        p->handCount++;
    }
}

void setupGame(Game* g)                        // nova hra: zamichat, rozdat 4 karty, otocit 1 kartu na stul
{
    createDeck(&g->deck);
    shuffleDeck(&g->deck);

    for (int i = 0; i < g->playerCount; i++)
    {
        g->players[i].handCount = 0;                // сброс рук
    }

    for (int k = 0; k < 4; k++)                     // раздает по одной карте, 4 круга
    {
        for (int i = 0; i < g->playerCount; i++)
        {
            liznoutDoRuky(g, &g->players[i]);
        }
    }

    g->deck.discardPile[g->deck.discardCount] = drawCard(&g->deck);   // otocena karta na stul
    g->deck.discardCount++;

    g->current = 0;                                  // первым ходит игрок 0
    g->activeSuit = g->deck.discardPile[g->deck.discardCount - 1].suit;
    g->pendingSevens = 0;                            // эфект первой карты не применяем
    g->aceActive = false;
}

int runGame(Game* g)                           // hlavni smycka hry, vraci index viteze
{
    while (true)
    {

        playTurn(g);

        if (hasWon(&g->players[g->current]))        // проверяем того, кто только что сходил
        {
            return g->current;
        }
        nextPlayer(g);
    }
}

void playTurn(Game* g)                         // jeden tah hrace, ktery je na tahu
{
    Player* p = &g->players[g->current];            // указатель, чтобы менять настоящую руку, а не копию
    Card top = g->deck.discardPile[g->deck.discardCount - 1];
    int index;

    
    if (p->isComputer)                         // 1) vyber karty
    {
        index = computerChooseCard(p, top, g->activeSuit, g->pendingSevens, g->aceActive);
    }
    else
    {
        if (g->multiplayer)
        {
            waitScreen(p->name);                    // экран только с именем, чтобы другие не видели карты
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
        while (index != -1 && !canPlay(p->hand[index], top, g->activeSuit, g->pendingSevens, g->aceActive))   // спрашивает, пока не выберет разрешённую карту или 0
        {
            printf("Tuto kartu nelze zahrat.\n");
            index = chooseCard(p);

        }
    }

    if (index == -1)                            // 2) hrac nehraje zadnou kartu
    {
        if (g->aceActive)
        {
            printf("%s stoji.\n", p->name);
            g->aceActive = false;                     // сброс туза, иначе стояли бы все слдующие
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

                                            // 3) hrac zahraje kartu
    Card c = p->hand[index];                        // запоминаем карту до удаления из руки

    for (int i = index; i < p->handCount - 1; i++)  // сдвигаем карты после неё влево
    {
        p->hand[i] = p->hand[i + 1];

    }
    p->handCount--;

    g->deck.discardPile[g->deck.discardCount] = c;  // кладём карту на стол
    g->deck.discardCount++;
    g->activeSuit = c.suit;

    printf("%s hraje: %s\n", p->name, cardToText(c));

    applyEffect(g, c);
}

void applyEffect(Game* g, Card c)              // specialni efekt karty: sedma, eso, svrsek
{
    if (c.rank == SEDM)
    {
        g->pendingSevens++;                         // семёрки складываются
    }
    else if (c.rank == ESO)
    {
        g->aceActive = true;
    }
    else if (c.rank == SVRSEK)
    {
        if (g->players[g->current].isComputer)
        {
            g->activeSuit = (Suit)(rand() % 4);     // комьютер выбирает масть случайно
        }
        else
        {
            g->activeSuit = chooseSuit();
        }
    }
}

void nextPlayer(Game* g)                       // posune tah na dalsiho hrace
{
    g->current = (g->current + 1) % g->playerCount;   // после последнего игрока снова 0
}

bool hasWon(const Player* p)                   // true, kdyz hrac nema zadne karty
{
    if (p->handCount == 0)
    {
        return true;
    }
    return false;
}
