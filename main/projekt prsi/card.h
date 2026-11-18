#pragma once
#include <string>
#include <vector>

enum Suit{srdce, listy, zaludy, kule};
enum Rank{sedm, osm, devet, deset, spodek, svrsek, kral, eso};

struct Card{Suit suit; Rank rank;};
struct Player{std::string name; std::vector<Card> hand; bool isComputer;};