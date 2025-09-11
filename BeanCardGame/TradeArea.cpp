#include "TradeArea.hpp"
#include <algorithm>

TradeArea::TradeArea() {
}

// Add a card to the trade area
TradeArea& TradeArea::operator+=(Card* card) {
    area.push_back(card);  // Add the card at the end of the list
    return *this;
}

// Check if a card can be legally added (same card type already exists in the area)
bool TradeArea::legal(Card* card) const {
    for (const auto& c : area) {
        if (c->getName() == card->getName()) {
            return true;  // Legal if card with the same name exists
        }
    }
    return false;  // Illegal if no such card exists
}

// Remove and return a card of the specified name (bean)
Card* TradeArea::trade(const std::string& beanName) {
    for (auto it = area.begin(); it != area.end(); ++it) {
        if ((*it)->getName() == beanName) {
            Card* card = *it;
            area.erase(it);  // Remove the card from the trade area
            return card;
        }
    }
    return nullptr;  // Return nullptr if no matching card is found
}

// Get the number of cards in the trade area
int TradeArea::numCards() const {
    return area.size();
}

// Print all cards in the trade area
void TradeArea::print(std::ostream& os) const {
    for (const auto& card : area) {
        os << *card << " ";  // Use the overloaded << operator for Card
    }
}

// Overload << operator to print all cards in the trade area
std::ostream& operator<<(std::ostream& os, const TradeArea& area) {
    area.print(os);  // Delegate to the print method
    return os;
}

// Destructor to clean up dynamically allocated cards
TradeArea::~TradeArea() {
    for (auto& card : area) {
        delete card;  // Clean up dynamically allocated cards
    }
}
