#include <iostream>
#include <stdexcept>
#include "DiscardPile.hpp"


// Add a card to the discard pile
DiscardPile& DiscardPile::operator+=(Card* card) {
    this->push_back(card); // Use std::vector's push_back
    return *this;
}

// Pick up the top card
Card* DiscardPile::pickUp() {
    if (!this->empty()) {
        Card* topCard = this->back(); // Access the last card
        this->pop_back(); // Remove it from the vector
        return topCard;
    }
    return nullptr; // Return nullptr if pile is empty
}

// View the top card without removing it
Card* DiscardPile::top() const {
    if (!this->empty()) {
        return this->back(); // Access the last card
    }
    return nullptr; // Return nullptr if pile is empty
}

// Print all cards in the discard pile, shows the last card placed first and so on
void DiscardPile::print(std::ostream& os) const {
    for (auto i = this->rbegin(); i != this->rend(); ++i) { // Use reverse iterator
        os << **i << " "; 
    }
}

// Overload << operator to print only the top card
std::ostream& operator<<(std::ostream& os, const DiscardPile& pile) {
    if (!pile.empty()) {
        os << *(pile.top()); // Print the top card
    }
    return os;
}

// Destructor to clean up dynamically allocated cards
DiscardPile::~DiscardPile() {
    for (auto& card : *this) {
        delete card; // Free each dynamically allocated card
    }
    this->clear(); // Clear the vector
    

}

bool DiscardPile::isEmpty(){
    return this->empty();
}
