#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "ui.h"

// Hlavni menu
int showMenu(void)
{
    int choice;

    printf("\n========== PRSI ==========\n");
    printf("1 - Single-player\n");
    printf("2 - Multi-player\n");
    printf("3 - Statistiky\n");
    printf("4 - Konec\n");
    printf("==========================\n");

    choice = readNumber(1, 4);

    return choice;
}


// Nacteni cisla z urciteho rozsahu
int readNumber(int min, int max)
{
    int number;
    int result;
    int ch;

    while (1)
    {
        printf("Zadej cislo (%d-%d): ", min, max);

        result = scanf("%d", &number);

        if (result == 1)
        {
            // Odstraneni zbytku vstupu
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (number >= min && number <= max)
            {
                return number;
            }
        }
        else
        {
            // Odstraneni spatneho vstupu
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        printf("Neplatny vstup, zkus to znovu.\n");
    }
}


// Nacteni jednoho radku do pole (bez '\n')
// Kdyz je radek delsi nez pole, zbytek se zahodi
static void readLine(char text[], int size)
{
    int ch;

    if (fgets(text, size, stdin) == NULL)
    {
        text[0] = '\0';
        return;
    }

    if (strchr(text, '\n') != NULL)
    {
        text[strcspn(text, "\n")] = '\0';
    }
    else
    {
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
}


// Nacteni prezdivky
std::string readName(void)
{
    char name[30];

    printf("Zadej prezdivku: ");
    readLine(name, sizeof(name));

    // Pokud je jmeno prazdne
    while (name[0] == '\0')
    {
        printf("Prezdivka nesmi byt prazdna.\n");
        printf("Zadej prezdivku: ");
        readLine(name, sizeof(name));
    }

    return std::string(name);
}


// Prevedeni karty na text
std::string cardToText(Card c)
{
    const char *suits[] =
    {
        "srdcova",
        "listova",
        "zaludova",
        "kulova"
    };

    const char *ranks[] =
    {
        "sedma",
        "osma",
        "devitka",
        "desitka",
        "spodek",
        "svrsek",
        "kral",
        "eso"
    };

    if (c.suit < srdce || c.suit > kule ||
        c.rank < sedm || c.rank > eso)
    {
        return "Neplatna karta";
    }

    return std::string(suits[c.suit]) + " " + ranks[c.rank];
}


// Vypis vrchni karty a aktivni barvy
void showTable(Card top, Suit activeSuit)
{
    printf("\nVrchni karta: %s\n", cardToText(top).c_str());

    printf("Aktivni barva: ");

    switch (activeSuit)
    {
        case srdce:
            printf("srdce\n");
            break;

        case listy:
            printf("listy\n");
            break;

        case zaludy:
            printf("zaludy\n");
            break;

        case kule:
            printf("kule\n");
            break;

        default:
            printf("neznama\n");
            break;
    }
}


// Vypis karet hrace
void showHand(const Player& p)
{
    int i;

    printf("\nKarty hrace %s:\n", p.name.c_str());

    for (i = 0; i < (int)p.hand.size(); i++)
    {
        printf("%d - %s\n", i + 1, cardToText(p.hand[i]).c_str());
    }
}


// Vyber karty
int chooseCard(const Player& p)
{
    int choice;

    printf("\nVyber kartu, kterou chces zahrat.\n");
    printf("0 - Dobrat kartu\n");

    choice = readNumber(0, (int)p.hand.size());

    if (choice == 0)
    {
        return -1;
    }

    return choice - 1;
}


// Vyber nove barvy po svrskovi
Suit chooseSuit(void)
{
    int choice;

    printf("\nVyber novou barvu:\n");
    printf("1 - Srdce\n");
    printf("2 - Listy\n");
    printf("3 - Zaludy\n");
    printf("4 - Kule\n");

    choice = readNumber(1, 4);

    return (Suit)(choice - 1);
}


// Obrazovka mezi tahy hracu
void waitScreen(const std::string& name)
{
    int ch;

    // Vymazani konzole
    printf("\n\n\n\n\n\n\n\n\n\n");

    printf("==========================\n");
    printf("       PRSI - TAH\n");
    printf("==========================\n");

    printf("Na tahu je hrac: %s\n", name.c_str());

    printf("\nStiskni Enter pro pokracovani...");

    // Cekani na Enter
    while ((ch = getchar()) != '\n' && ch != EOF);
}


// Vypis viteze
void showWinner(const std::string& name)
{
    printf("\n==========================\n");
    printf("       KONEC HRY\n");
    printf("==========================\n");

    printf("Vitezem se stava: %s!\n", name.c_str());

    printf("==========================\n");
}
