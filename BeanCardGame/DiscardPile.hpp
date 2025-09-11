#ifndef DISCARDPILE_HPP
#define DISCARDPILE_HPP

#include <vector>
#include <iostream>
#include "Card.hpp"
#include "CardFactory.hpp"

class DiscardPile : public std::vector<Card*>{
public:
    // Constructors
    DiscardPile()=default;

    // Add a card to the discard pile
    DiscardPile& operator+=(Card* card);

    // Pick up the top card
    Card* pickUp();

    // View the top card
    Card* top() const;

    // Print all cards in the discard pile
    void print(std::ostream& os) const;

    // Overload << operator to print only the top card
    friend std::ostream& operator<<(std::ostream& os, const DiscardPile& pile);

    // Destructor to clean up dynamically allocated cards
    ~DiscardPile();
    
    bool isEmpty();
};

#endif
