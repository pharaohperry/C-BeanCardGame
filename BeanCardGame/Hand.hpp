#ifndef HAND_H
#define HAND_H

#include <list>
#include <iostream>
#include "Card.hpp"
#include "CardFactory.hpp"

class Hand {
public:
    // Default constructor, initializes an empty hand
    Hand();

    // Adds a card to the rear of the hand
    Hand& operator+=(Card* card);

    // Removes and returns the top card from the hand
    Card* play();

    // Returns but does not remove the top card
    Card* top();

    // Returns and removes the card at a given index
    Card* operator[](int index);

    // Prints the cards in the hand
    friend std::ostream& operator<<(std::ostream& os, const Hand& hand);
    
    bool isEmpty();

    std::list<Card*> cards;  // List of cards in the hand
};


#endif
