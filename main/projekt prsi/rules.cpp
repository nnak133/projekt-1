
#include <stdlib.h>
#include "rules.h"

// Kontrola platnosti barvy
bool isValidSuit(Suit suit)
{
    return suit >= srdce && suit <= kule;
}

// Kontrola platnosti hodnoty
bool isValidRank(Rank rank)
{
    return rank >= sedm && rank <= eso;
}

// Kontrola, zda je karta speciální
bool isSpecialCard(Card c)
{
    return c.rank == sedm ||
           c.rank == svrsek ||
           c.rank == eso;
}

// Kontrola, zda lze kartu zahrát
bool canPlay(Card c, Card top, Suit activeSuit,
             int pendingSevens, bool aceActive)
{
    // Kontrola platnosti karty
    if (!isValidSuit(c.suit) || !isValidRank(c.rank))
        return false;

    // Kontrola aktivní barvy
    if (!isValidSuit(activeSuit))
        return false;

    // Aktivní sedmička
    if (pendingSevens > 0)
    {
        return c.rank == sedm;
    }

    // Aktivní eso
    if (aceActive)
    {
        return c.rank == eso;
    }

    // Svršek lze zahrát na jakoukoliv kartu
    if (c.rank == svrsek)
    {
        return true;
    }

    // Stejná barva nebo stejná hodnota
    if (c.suit == activeSuit || c.rank == top.rank)
    {
        return true;
    }

    return false;
}

// Kontrola, zda hráč musí dobírat
bool mustDraw(int pendingSevens, bool aceActive)
{
    // Při aktivní sedmičce musí hráč dobírat,
    // pokud nemůže přebít další sedmičkou.
    if (pendingSevens > 0)
        return true;

    // Při aktivním esu hráč stojí.
    if (aceActive)
        return false;

    // Běžný tah: hráč může, ale nemusí dobírat.
    return false;
}

// Určení počtu karet k dobrání
int getDrawCount(int pendingSevens)
{
    if (pendingSevens > 0)
        return pendingSevens * 2;

    return 1;
}


// Tah pocitace: vybere nahodnou kartu z tech, ktere lze zahrat
int computerChooseCard(const Player& p, Card top, Suit activeSuit,
                       int pendingSevens, bool aceActive)
{
    std::vector<int> moznosti;

    for (int i = 0; i < (int)p.hand.size(); i++)
    {
        if (canPlay(p.hand[i], top, activeSuit, pendingSevens, aceActive))
        {
            moznosti.push_back(i);
        }
    }

    // Zadna karta nejde zahrat -> liznout
    if (moznosti.size() == 0)
        return -1;

    return moznosti[rand() % moznosti.size()];
}
