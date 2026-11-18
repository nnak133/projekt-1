#pragma once

#ifndef STATS_H
#define STATS_H

#define MAX_NAME 50
#define MAX_STATS 100
#define TOP_STATS 10

#define STATS_FILE "stats.txt"

// Struktura statistiky jednoho hrace
typedef struct {
    char name[MAX_NAME];
    int wins;
} StatEntry;

// Nacte statistiky ze souboru
// Pokud soubor neexistuje, vrati 0
int loadStats(StatEntry stats[], int maxCount);

// Seradi statistiky a ulozi maximalne 10 hracu
void saveStats(StatEntry stats[], int count);

// Prida hraci jedno vitezstvi
void addWin(const char name[]);

// Vypise 10 nejuspesnejsich hracu
void showStats(void);

// Seradi hrace podle poctu vitezstvi
void sortStats(StatEntry stats[], int count);

#endif
