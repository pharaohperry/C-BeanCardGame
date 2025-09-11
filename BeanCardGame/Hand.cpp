#include "Hand.hpp"
#include "CardFactory.hpp"
#include <iostream>
#include <stdexcept>

// Default constructor initializes an empty hand
Hand::Hand() {
    // The hand starts empty, cards will be added later using operator+= or play()
}

// Adds a card to the rear of the hand
Hand& Hand::operator+=(Card* card) {
    cards.push_back(card);
    return *this;
}

// Removes and returns the top card from the hand
Card* Hand::play() {
    if (cards.empty()) {
        return nullptr;  // No card to play
    }
    Card* topCard = cards.front();
    cards.pop_front();
    return topCard;
}

// Returns but does not remove the top card
Card* Hand::top() {
    if (cards.empty()) {
        return nullptr;  // No card to show
    }
    return cards.front();
}

// Returns and removes the card at a given index
Card* Hand::operator[](int index) {
    if (index < 0 || index >= cards.size()) {
        return nullptr;  // Index out of range
    }

    auto it = cards.begin();
    std::advance(it, index);
    Card* card = *it;
    cards.erase(it);  // Remove the card at the given index
    return card;
}

// Prints the cards in the hand in order
std::ostream& operator<<(std::ostream& os, const Hand& hand) {
    for (const auto& card : hand.cards) {
        card->print(os);
        os << " ";
    }
    return os;
}

bool Hand::isEmpty(){
    return cards.empty();
}


