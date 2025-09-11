#ifndef CHAIN_HPP
#define CHAIN_HPP

#include <vector>
#include <typeinfo>
#include <stdexcept>
#include "Card.hpp"
#include "Chain_Base.h"

class IllegalType : public std::runtime_error {
public:
    IllegalType() : std::runtime_error("Card type does not match the chain type.") {}
};

template <typename T>
class Chain : public Chain_Base {
private:
    std::vector<T*> cards;  // Holds cards of type T*

public:
    // Constructor
    Chain() = default;
    
    void addCard(Card* card) override {
            *this += card; // Forward the call to operator+=
        }

    // Add a card to the chain
    Chain<T>& operator+=(Card* card) {
           T* derivedCard = dynamic_cast<T*>(card);
           if (derivedCard == nullptr) {
               throw IllegalType();  // Let the exception propagate
           }
           cards.push_back(derivedCard);  // Add the card to the chain
           return *this;
       }

    // Count the coins earned by selling the chain
    int sell() const override {
        if (cards.empty()) return 0;
        int numCards = cards.size();
        return cards.front()->getCardsPerCoin(numCards);  // Use the first card's logic
    }

    // Print the chain (e.g., "Red RRR")
    void print(std::ostream& os) const override {
        if (!cards.empty()) {
            os << cards.front()->getName() << " ";  // Print the bean name
            for (const auto& card : cards) {
                os << *card;  // Print the cards using the overloaded << operator
            }
        }
    }
    
    bool isEmpty() const override{
        return cards.empty();
    }

    // Destructor to clean up dynamically allocated cards
    ~Chain() {
        for (auto& card : cards) {
            delete card;
        }
    }
};



#endif
