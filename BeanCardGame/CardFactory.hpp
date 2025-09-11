#ifndef CARDFACTORY_H
#define CARDFACTORY_H

#include <vector>
#include "Card.hpp"
#include "Deck.hpp"

class CardFactory {
public:
    // Constructor creates all cards for the game
    CardFactory();

    // Singleton pattern to get the single instance of the factory
    static CardFactory* getFactory();

    // Returns the vector of all cards in the game
    std::vector<Card*> getCards() const;

    // Returns a shuffled deck of all cards
    Deck getDeck() const;

private:
    // Private constructor for singleton
    CardFactory(const CardFactory&) = delete;
    CardFactory& operator=(const CardFactory&) = delete;

    // Static instance pointer for the singleton
    static CardFactory* instance;

    // Vector of all cards in the game
    std::vector<Card*> cards;
};

#endif // CARDFACTORY_H
