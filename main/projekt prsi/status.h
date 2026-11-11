#pragma once
#include <string>
#include <vector>

const std::string STATS_FILE = "stats.txt";

struct StatEntry { std::string name; int wins; };

std::vector<StatEntry> loadStats();         // načte soubor; když neexistuje, vrátí prázdný seznam
void saveStats(std::vector<StatEntry>& s);  // seřadí podle výher a uloží max. 10 řádků
void addWin(const std::string& name);       // načte, přičte výhru (nebo přidá hráče), uloží
void showStats();                           // vypíše top 10