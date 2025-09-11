#ifndef TRADEAREA_HPP
#define TRADEAREA_HPP

#include <list>
#include <string>
#include <iostream>
#include "Card.hpp"
#include "CardFactory.hpp"

class TradeArea {
public:
    // Constructor
    TradeArea();

    // Add a card to the trade area
    TradeArea& operator+=(Card* card);

    // Check if the card can be legally added to the trade area
    bool legal(Card* card) const;

    // Remove and return a card based on its bean name
    Card* trade(const std::string& beanName);

    // Get the number of cards in the trade area
    int numCards() const;

    // Print all cards in the trade area
    void print(std::ostream& os) const;

    // Overload << operator to print all cards
    friend std::ostream& operator<<(std::ostream& os, const TradeArea& area);

    // Destructor to clean up dynamically allocated cards
    ~TradeArea();


    std::list<Card*> area;  // The list of cards in the trade area
};

#endif
