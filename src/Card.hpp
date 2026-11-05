#pragma once
#include <string>

enum class Suit { Spades, Hearts, Diamonds, Clubs };

enum class Rank {
    Two = 2, Three, Four, Five, Six, Seven, Eight, Nine, Ten,
    Jack, Queen, King, Ace
};

class Card {
public:
    Card(Rank rank, Suit suit);

    Rank rank() const;
    Suit suit() const;
    int value() const;
    std::string toString() const;

private:
    Rank m_rank;
    Suit m_suit;
};