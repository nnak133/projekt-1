
#ifndef STATS_H
#define STATS_H


#define MAX_NAME 50
#define MAX_STATS 100
#define TOP_STATS 10


#define STATS_FILE "stats.txt"


typedef struct {
    char name[MAX_NAME]; /* Jméno hráèe jako pole znakù */
    int wins;            /* Celkový poèet výher */
} StatEntry;


int loadStats(StatEntry stats[], int maxCount);

/* Seøadí statistiky a uloží do souboru maximálnì TOP_STATS (10) nejlepších hráèù */
void saveStats(StatEntry stats[], int count);

/* Pøidá hráèi s daným jménem jedno vítìzství a aktualizuje uložené statistiky */
void addWin(const char name[]);

/* Vypíše tabulku 10 nejúspìšnìjších hráèù na obrazovku */
void showStats(void);

/* Seøadí pole hráèù sestupnì podle poètu vítìzství */
void sortStats(StatEntry stats[], int count);

#endif 
