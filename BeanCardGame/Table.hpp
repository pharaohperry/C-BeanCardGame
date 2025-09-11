#ifndef TABLE_HPP
#define TABLE_HPP

#include <iostream>
#include <string>
#include "Player.hpp"
#include "Deck.hpp"
#include "DiscardPile.hpp"
#include "TradeArea.hpp"

class Table {
    

public:
    Player player1;
    Player player2;
    Deck deck;
    DiscardPile discardPile;
    TradeArea tradeArea;
    // Constructor
    Table(const std::string& player1Name, const std::string& player2Name, const CardFactory* cardFactory)
        : player1(player1Name), player2(player2Name), deck(cardFactory->getDeck()) {}

    // Check if a player has won
    bool win(std::string& winnerName) {
        if (deck.isEmpty()) {
            if (player1.getNumCoins() > player2.getNumCoins()) {
                winnerName = player1.getName();
                return true;
            } else if (player2.getNumCoins() > player1.getNumCoins()) {
                winnerName = player2.getName();
                return true;
            }
            winnerName = "Tie";
            return true;
        }
        return false;
    }

    // Print a player's hand
    void printHand(bool showAll) const {
        std::cout << player1.getName() << "'s hand: ";
        player1.printHand(std::cout, showAll);
        std::cout << std::endl;

        std::cout << player2.getName() << "'s hand: ";
        player2.printHand(std::cout, showAll);
        std::cout << std::endl;
    }

    // Overload << operator to print the table
    friend std::ostream& operator<<(std::ostream& os, const Table& table) {
        os << "Discard Pile's Top Card: " << table.discardPile << std::endl;
        os << "Trade Area: " << table.tradeArea << std::endl;
        os << "Remaining Cards in Deck: " << table.deck.size() << std::endl;
        os << table.player1.getName() << "'s Chains: ";
                if (table.player1.getNumChains() == 0) {
                    os << "No chains";
                } else {
                    for (size_t i = 0; i < table.player1.chains.size(); ++i) {
                        if (table.player1.chains[i]) {
                            os << *table.player1.chains[i] << " ";
                        }
                    }
                }
                os << std::endl;

                os << table.player2.getName() << "'s Chains: ";
                if (table.player2.getNumChains() == 0) {
                    os << "No chains";
                } else {
                    for (size_t i = 0; i < table.player2.chains.size(); ++i) {
                        if (table.player2.chains[i]) {
                            os << *table.player2.chains[i] << " ";
                        }
                    }
                }
                os << std::endl;
        return os;
    }
};

#endif
