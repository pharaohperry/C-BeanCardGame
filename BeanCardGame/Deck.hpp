#ifndef DECK_H
#define DECK_H

#include <vector>
#include <iostream>
#include "Card.hpp"

class CardFactory;  // Forward declaration

class Deck : public std::vector<Card*> {
public:
    // Constructor that builds the deck from a CardFactory
    Deck(const CardFactory* factory);

    // Draws and removes the top card from the deck
    Card* draw();

    // Friend function to insert all cards in the deck to an ostream
    friend std::ostream& operator<<(std::ostream& os, const Deck& deck);
    
    bool isEmpty();
};

#endif // DECK_H

