#include <stdlib.h> 
#include "rules.h"  

/* Kontrola platnosti barvy*/
bool isValidSuit(Suit suit)
{
    return suit >= SRDCE && suit <= KULE;
}

/* Kontrola platnosti hodnoty */
bool isValidRank(Rank rank)
{
    return rank >= SEDM && rank <= ESO;
}

/* Kontrola, zda má karta speciální efekt */
bool isSpecialCard(Card c)
{
    return c.rank == SEDM ||
        c.rank == SVRSEK ||
        c.rank == ESO;
}

/* Kontrola, zda lze kartu 'c' zahrát na vrchní kartu 'top' za aktuálního stavu hry */
bool canPlay(Card c, Card top, Suit activeSuit,
    int pendingSevens, bool aceActive)
{
    /* Kontrola platnosti hodnot karty a aktivní barvy */
    if (!isValidSuit(c.suit) || !isValidRank(c.rank))
        return false;

    if (!isValidSuit(activeSuit))
        return false;

    /* Pokud leží aktivní sedmička, lze ji přebít pouze další sedmičkou */
    if (pendingSevens > 0)
    {
        return c.rank == SEDM;
    }

    /* Pokud leží aktivní eso, lze ho přebít pouze dalším esem */
    if (aceActive)
    {
        return c.rank == ESO;
    }

    /* Svršek mění barvu a lze ho zahrát na jakoukoliv kartu */
    if (c.rank == SVRSEK)
    {
        return true;
    }

    /* Běžný tah: musí souhlasit aktuálně platná barva nebo hodnota vrchní karty */
    if (c.suit == activeSuit || c.rank == top.rank)
    {
        return true;
    }

    return false;
}


bool mustDraw(int pendingSevens, bool aceActive)
{
    /* Při aktivní sedmičce musí hráč dobírat, pokud nemá sedmu na přebití */
    if (pendingSevens > 0)
        return true;

    /* Při aktivním esu hráč nedobírá, ale stojí */
    if (aceActive)
        return false;

    /* Běžný tah */
    return false;
}

/* Určení počtu karet k dobrání podle nahromaděných sedmiček */
int getDrawCount(int pendingSevens)
{
    if (pendingSevens > 0)
        return pendingSevens * 2;

    return 1;
}

/* Tah počítače: vybere náhodnou kartu z těch, které lze podle pravidel zahrát */
int computerChooseCard(const Player* p, Card top, Suit activeSuit,
    int pendingSevens, bool aceActive)
{
    /* Pole pro uložení indexů hratelných karet (náhrada za std::vector<int>) */
    int moznosti[MAX_HAND_SIZE];
    int pocetMoznosti = 0;

    /* Projdeme všechny karty, které má počítač v ruce */
    for (int i = 0; i < p->handCount; i++)
    {
        if (canPlay(p->hand[i], top, activeSuit, pendingSevens, aceActive))
        {
            /* Uložíme index hratelné karty a zvýšíme počítadlo (náhrada za .push_back(i)) */
            moznosti[pocetMoznosti] = i;
            pocetMoznosti++;
        }
    }

    /* Žádná karta nejde zahrát -> počítač musí líznout nebo stát */
    if (pocetMoznosti == 0)
        return -1;

    /* Vrátíme náhodně vybraný index z povolených karet */
    return moznosti[rand() % pocetMoznosti];
}
