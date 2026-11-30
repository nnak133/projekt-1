
#ifndef CARD_H
#define CARD_H

#include <stdbool.h>


#define MAX_HAND_SIZE 32  /* Maximální poèet karet které */
#define MAX_NAME_LEN 50   /* délka jména hráèe*/


typedef enum {
    SRDCE,
    LISTY,
    ZALUDY,
    KULE
} Suit;


typedef enum {
    SEDM,
    OSM,
    DEVET,
    DESET,
    SPODEK,
    SVRSEK,
    KRAL,
    ESO
} Rank;

typedef struct {
    Suit suit;  /* Barva karty */
    Rank rank;  /* Hodnota karty */
} Card;

typedef struct {
    char name[MAX_NAME_LEN];   
    Card hand[MAX_HAND_SIZE];  
    int handCount;             /* Aktuální poèet karet v ruce */
    bool isComputer;           /* PC nebo èlovìk */
} Player;

#endif 
