#include "Deck.hpp"
#include "CardFactory.hpp"
#include <algorithm>
#include <random>

Deck::Deck(const CardFactory* factory) {
    // Get the list of cards from the factory
    std::vector<Card*> cardList = factory->getCards();
    
    // Add all cards to the deck
    for (Card* card : cardList) {
        this->push_back(card);
    }

    // Shuffle the deck using random device
    std::shuffle(this->begin(), this->end(), std::random_device());
}

Card* Deck::draw() {
    if (!this->empty()) {
        Card* topCard = this->back();
        this->pop_back();
        return topCard;
    }
    return nullptr; // Return nullptr if deck is empty
}

std::ostream& operator<<(std::ostream& os, const Deck& deck) {
    for (auto i = deck.rbegin(); i != deck.rend(); ++i) { // Use reverse iterator
        os << **i << " "; // Dereference the iterator and the Card* to access the Card
    }
    return os;
}

bool Deck::isEmpty(){
    return this->empty();
}
