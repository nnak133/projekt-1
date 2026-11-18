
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


// Nacteni prezdivky
void readName(char name[], int size)
{
    printf("Zadej svoji prezdivku: ");

    if (fgets(name, size, stdin) != NULL)
    {
        name[strcspn(name, "\n")] = '\0';
    }

    // Pokud je jmeno prazdne
    while (name[0] == '\0')
    {
        printf("Prezdivka nesmi byt prazdna.\n");
        printf("Zadej svoji prezdivku: ");

        if (fgets(name, size, stdin) != NULL)
        {
            name[strcspn(name, "\n")] = '\0';
        }
    }
}


// Prevedeni karty na text
void cardToText(Card c, char text[], int size)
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
        snprintf(text, size, "Neplatna karta");
        return;
    }

    snprintf(text, size, "%s %s",
             suits[c.suit], ranks[c.rank]);
}


// Vypis vrchni karty a aktivni barvy
void showTable(Card top, Suit activeSuit)
{
    char text[50];

    cardToText(top, text, sizeof(text));

    printf("\nVrchní karta: %s\n", text);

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
            printf("neznamá\n");
            break;
    }
}


// Vypis karet hrace
void showHand(const Player *p)
{
    char text[50];
    int i;

    printf("\nKarty hrace %s:\n", p->name);

    for (i = 0; i < p->cardCount; i++)
    {
        cardToText(p->hand[i], text, sizeof(text));

        printf("%d - %s\n", i + 1, text);
    }
}


// Vyber karty
int chooseCard(const Player *p)
{
    int choice;

    printf("\nVyber kartu, kterou chces zahrat.\n");
    printf("0 - Dobrat kartu\n");

    choice = readNumber(0, p->cardCount);

    if (choice == 0)
    {
        return -1;
    }

    return choice - 1;
}


// Vyber nove barvy po svrs ku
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
void waitScreen(const char name[])
{
    int ch;

    // Vymazani konzole
    printf("\n\n\n\n\n\n\n\n\n\n");

    printf("==========================\n");
    printf("       PRSI - TAH\n");
    printf("==========================\n");

    printf("Na tahu je hrac: %s\n", name);

    printf("\nStiskni Enter pro pokracovani...");

    // Cekani na Enter
    while ((ch = getchar()) != '\n' && ch != EOF);
}


// Vypis viteze
void showWinner(const char name[])
{
    printf("\n==========================\n");
    printf("       KONEC HRY\n");
    printf("==========================\n");

    printf("Vitezem se stava: %s!\n", name);

    printf("==========================\n");
}
