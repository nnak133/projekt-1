#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "ui.h"

/* Hlavní menu  */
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
            
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (number >= min && number <= max)
            {
                return number;
            }
        }
        else
        {
            
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        printf("Neplatny vstup, zkus to znovu.\n");
    }
}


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

/* Naètení pøezdívky hráèe  */
void readName(char* name, int maxLen)
{
    printf("Zadej prezdivku: ");
    readLine(name, maxLen);

    /* Pokud je jméno prázdné, ptáme se znovu */
    while (name[0] == '\0')
    {
        printf("Prezdivka nesmi byt prazdna.\n");
        printf("Zadej prezdivku: ");
        readLine(name, maxLen);
    }
}

/* Pøevedení karty na èitelný textový øetìzec */
const char* cardToText(Card c)
{
    
    static char text[40];

    const char* suits[] =
    {
        "srdcova",
        "listova",
        "zaludova",
        "kulova"
    };

    const char* ranks[] =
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

    if (c.suit < SRDCE || c.suit > KULE ||
        c.rank < SEDM || c.rank > ESO)
    {
        return "Neplatna karta";
    }

    /* Bezpeèné spojení barvy a hodnoty do jednoho øetìzce  */
    snprintf(text, sizeof(text), "%s %s", suits[c.suit], ranks[c.rank]);

    return text;
}

/* Výpis vrchní karty na stole a aktuálnì aktivní barvy */
void showTable(Card top, Suit activeSuit)
{
    printf("\nVrchni karta: %s\n", cardToText(top));

    printf("Aktivni barva: ");

    switch (activeSuit)
    {
    case SRDCE:
        printf("srdce\n");
        break;

    case LISTY:
        printf("listy\n");
        break;

    case ZALUDY:
        printf("zaludy\n");
        break;

    case KULE:
        printf("kule\n");
        break;

    default:
        printf("neznama\n");
        break;
    }
}

/* Výpis karet v ruce hráèe  */
void showHand(const Player* p)
{
    int i;

    printf("\nKarty hrace %s:\n", p->name);

    for (i = 0; i < p->handCount; i++)
    {
        printf("%d - %s\n", i + 1, cardToText(p->hand[i]));
    }
}

/* Výbìr karty z ruky hráèe */
int chooseCard(const Player* p)
{
    int choice;

    printf("\nVyber kartu, kterou chces zahrat.\n");
    printf("0 - Dobrat kartu\n");

    choice = readNumber(0, p->handCount);

    if (choice == 0)
    {
        return -1;
    }

    return choice - 1;
}

/* Výbìr nové barvy po zahrání svrška */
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

/* Obrazovka mezi tahy hráèù v režimu multiplayer  */
void waitScreen(const char* name)
{
    int ch;

    /* Odøádkování pro skrytí karet pøedchozího hráèe */
    printf("\n\n\n\n\n\n\n\n\n\n");

    printf("==========================\n");
    printf("       PRSI - TAH\n");
    printf("==========================\n");

    printf("Na tahu je hrac: %s\n", name);

    printf("\nStiskni Enter pro pokracovani...");

   
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/* Výpis vítìze na konci hry */
void showWinner(const char* name)
{
    printf("\n==========================\n");
    printf("       KONEC HRY\n");
    printf("==========================\n");

    printf("Vitezem se stava: %s!\n", name);

    printf("==========================\n");
}
