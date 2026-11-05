#include "Card.hpp"
#include <string>

Card::Card(Rank rank, Suit suit) : m_rank(rank), m_suit(suit) {}

Rank Card::rank() const { return m_rank; }
Suit Card::suit() const { return m_suit; }

int Card::value() const {
    switch (m_rank) {
        case Rank::Jack:
        case Rank::Queen:
        case Rank::King: return 10;
        case Rank::Ace:  return 11;
        default:         return static_cast<int>(m_rank);
    
    }
}

std::string Card::toString() const {
    std::string r;
    switch (m_rank) {
        case Rank::Jack:  r = "J"; break;
        case Rank::Queen: r = "Q"; break;
        case Rank::King:  r = "K"; break;
        case Rank::Ace:   r = "A"; break;
        default:          r = std::to_string(static_cast<int>(m_rank)); break;
    }

   std::string s;
    switch (m_suit) {
        case Suit::Spades:   s = "♠"; break;
        case Suit::Hearts:   s = "♥"; break;
        case Suit::Diamonds: s = "♦"; break;
        case Suit::Clubs:    s = "♣"; break;
    }

    return r + s;
}
