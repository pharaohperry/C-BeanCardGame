#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include <iostream>
#include <vector>
#include "Chain.h"
#include "Hand.hpp"

class NotEnoughCoins : public std::exception {
public:
    const char* what() const noexcept override {
        return "Not enough coins to buy a third chain.";
    }
};

class Player {
private:
    std::string name;
    int coins;
    int maxChains; // Max chains (2 or 3)

public:
    Hand* hand; // Pointer to the player's hand
    
    std::vector<Chain_Base*> chains; // Chains of any type
    // Constructor
    Player(const std::string& playerName)
        : name(playerName), coins(0), maxChains(2), hand(new Hand()) {
        // Do not pre-initialize chains with nullptr
        chains.reserve(maxChains); // Reserve space for up to maxChains
    }


    // Destructor
    ~Player() {
        delete hand;
        for (auto chain : chains) {
            delete chain;
        }
    }

    // Get player's name
    std::string getName() const { return name; }

    // Get the number of coins
    int getNumCoins() const { return coins; }

    // Add coins
    Player& operator+=(int amount) {
        coins += amount;
        return *this;
    }

    // Get the maximum number of chains
    int getMaxNumChains() const { return maxChains; }

    // Get the number of non-empty chains
    int getNumChains() const {
        int nonZeroChains = 0;
        for (const auto& chain : chains) {
            if (chain && !chain->isEmpty()) {
                ++nonZeroChains;
            }
        }
        return nonZeroChains;
    }

    // Access chain at a specific index
    Chain_Base& operator[](int i) {
        if (i < 0 || i >= static_cast<int>(chains.size())) {
            throw std::out_of_range("Invalid chain index");
        }
        return *chains[i];
    }

    // Buy a third chain
    void buyThirdChain() {
        try {
            if (coins < 3) {
                throw NotEnoughCoins();  // Throws exception if there are not enough coins
            }
            if (maxChains < 3) {
                maxChains = 3;
                coins -= 3;
            }
        } catch (const NotEnoughCoins& e) {
            // Handle the exception here if needed (e.g., log it)
            std::cerr << "Error: " << e.what() << std::endl;
            // Optionally, perform any necessary cleanup or recovery
            // You may not need to rethrow unless you want it to propagate
        }
    }


    // Print player's hand
    void printHand(std::ostream& os, bool showAll) const {
        if (showAll) {
            os << *hand; // Print the entire hand
        } else if (!hand->isEmpty()) {
            os << *(hand->top()); // Print the top card only
        }
    }

    // Overload << operator to print player details
    friend std::ostream& operator<<(std::ostream& os, const Player& player) {
        os << player.name << " " << player.coins << " coins" << std::endl;
        os << "Hand: ";
            player.printHand(os, true); // Print the entire hand
            os << std::endl;
        os << "Chain(s): \n";
        for (size_t i = 0; i < player.chains.size(); ++i) {
            if (player.chains[i]) {
                os << *player.chains[i] << std::endl; // Use Chain's << operator
            }
        }
        return os;
    }
};


#endif // PLAYER_HPP
