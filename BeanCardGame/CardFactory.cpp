#include "CardFactory.hpp"
#include "Card.hpp"
#include "Deck.hpp"
#include <algorithm>
#include <random>

CardFactory* CardFactory::instance = nullptr;

CardFactory::CardFactory() {
    // Create 104 cards (example cards)
    for (int i = 0; i < 20; ++i) { cards.push_back(new Blue()); }
    for (int i = 0; i < 18; ++i) { cards.push_back(new Chili()); }
    for (int i = 0; i < 16; ++i) { cards.push_back(new Stink()); }
    for (int i = 0; i < 14; ++i) { cards.push_back(new Green()); }
    for (int i = 0; i < 12; ++i) { cards.push_back(new soy()); }
    for (int i = 0; i < 10; ++i) { cards.push_back(new black()); }
    for (int i = 0; i < 8; ++i) { cards.push_back(new Red()); }
    for (int i = 0; i < 6; ++i) { cards.push_back(new garden()); }
}

CardFactory* CardFactory::getFactory() {
    if (instance == nullptr) {
        instance = new CardFactory();
    }
    return instance;
}

std::vector<Card*> CardFactory::getCards() const {
    return cards;
}

Deck CardFactory::getDeck() const {
    Deck deck(this);  // Use the factory to generate the deck
    return deck;
}
