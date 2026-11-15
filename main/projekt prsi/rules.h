#pragma once
#include "card.h"
#include <stdbool.h>

bool canPlay(Card c, Card top, Suit activeSuit, int pendingSevens, bool aceActive);
