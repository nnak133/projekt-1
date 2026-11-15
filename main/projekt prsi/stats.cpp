
#include <stdio.h>
#include <string.h>
#include "stats.h"


// Nacteni statistik ze souboru
int loadStats(StatEntry stats[], int maxCount)
{
    FILE *file;
    int count = 0;

    file = fopen(STATS_FILE, "r");

    // Pokud soubor neexistuje, vratime prazdny seznam
    if (file == NULL)
    {
        return 0;
    }

    // Nacitani jednotlivych hracu
    while (count < maxCount &&
           fscanf(file, " %49[^;];%d",
                  stats[count].name,
                  &stats[count].wins) == 2)
    {
        if (stats[count].wins < 0)
            continue;

        count++;
    }

    fclose(file);

    return count;
}


// Serazeni hracu podle poctu vitezstvi
void sortStats(StatEntry stats[], int count)
{
    int i, j;
    StatEntry temp;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (stats[j].wins < stats[j + 1].wins)
            {
                temp = stats[j];
                stats[j] = stats[j + 1];
                stats[j + 1] = temp;
            }
        }
    }
}


// Ulozeni statistik do souboru
void saveStats(StatEntry stats[], int count)
{
    FILE *file;
    int i;
    int limit = count;

    // Serazeni statistik
    sortStats(stats, count);

    // Ulozime maximalne 10 hracu
    if (limit > TOP_STATS)
    {
        limit = TOP_STATS;
    }

    file = fopen(STATS_FILE, "w");

    if (file == NULL)
    {
        printf("Chyba pri ukladani statistik.\n");
        return;
    }

    for (i = 0; i < limit; i++)
    {
        fprintf(file, "%s;%d\n",
                stats[i].name,
                stats[i].wins);
    }

    fclose(file);
}


// Pridani vitezstvi hraci
void addWin(const char name[])
{
    StatEntry stats[MAX_STATS];

    int count;
    int i;

    // Nacteni existujicich statistik
    count = loadStats(stats, MAX_STATS);

    // Zjistime, zda uz hrac existuje
    for (i = 0; i < count; i++)
    {
        if (strcmp(stats[i].name, name) == 0)
        {
            stats[i].wins++;

            saveStats(stats, count);

            return;
        }
    }

    // Pokud hrac jeste neexistuje
    if (count < MAX_STATS)
    {
        strcpy(stats[count].name, name);

        stats[count].wins = 1;

        count++;
    }

    // Ulozeni upravenych statistik
    saveStats(stats, count);
}


// Zobrazeni TOP 10 hracu
void showStats(void)
{
    StatEntry stats[MAX_STATS];

    int count;
    int i;
    int limit;

    // Nacteni statistik
    count = loadStats(stats, MAX_STATS);

    // Serazeni podle vitezstvi
    sortStats(stats, count);

    limit = count;

    if (limit > TOP_STATS)
    {
        limit = TOP_STATS;
    }

    printf("\n========== TOP 10 HRACU ==========\n");

    if (count == 0)
    {
        printf("Zatim nejsou ulozeny zadne statistiky.\n");
    }

    for (i = 0; i < limit; i++)
    {
        printf("%d. %-20s %d vyher\n",
               i + 1,
               stats[i].name,
               stats[i].wins);
    }

    printf("==================================\n");
}

