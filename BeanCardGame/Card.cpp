#include "Card.hpp"
#include "CardFactory.hpp"
#include "Deck.hpp"
#include "Hand.hpp"
#include "DiscardPile.hpp"
#include "TradeArea.hpp"
#include "Chain.h"
#include "Player.hpp"
#include "Table.hpp"
using namespace std;


void gameplayLoop(Table& table, CardFactory* cardFactory) {
    while (!table.deck.isEmpty()) {
        for (int turn = 0; turn < 2; ++turn) {
            Player& currentPlayer = (turn == 0) ? table.player1 : table.player2;

            // Display the current table state
            std::cout << "\nCurrent Table State:\n" << table << std::endl;

            // Draw the top card from the deck
            if (!table.deck.isEmpty()) {
                std::cout << currentPlayer.getName() << " turn!" << std::endl;
                *currentPlayer.hand += table.deck.draw();
                std::cout << currentPlayer.getName() << " draws a card from the deck." << std::endl;
            }

            // Step 1: Handle TradeArea cards
            std::cout << "Processing cards in the TradeArea..." << std::endl;

            for (auto it = table.tradeArea.area.begin(); it != table.tradeArea.area.end(); /* no increment here */) {
                Card* card = *it; // Dereference iterator to get the Card pointer
                bool addedToChain = false;

                // Try to add the card to an existing chain
                for (auto& chain : currentPlayer.chains) {
                    if (chain) {
                        try {
                            chain->addCard(card);      // Try adding card to an existing chain
                            addedToChain = true;
                            std::cout << "Added " << *card << " to an existing chain." << std::endl;

                            // Remove the card from TradeArea after adding to chain
                            it = table.tradeArea.area.erase(it);
                            break;
                        } catch (const IllegalType&) {
                            // Card doesn't match this chain; continue to the next
                            continue;
                        }
                    }
                }

                // If no matching chain exists, discard the card
                if (!addedToChain) {
                    // Discard the card to the Discard Pile immediately
                    table.discardPile += card;
                    std::cout << "Card " << *card << " discarded to the Discard Pile." << std::endl;

                    // Remove the card from TradeArea
                    it = table.tradeArea.area.erase(it);
                }
            }


            // Step 2:
            bool continuePlaying = true; // Player decides whether to continue playing cards

            while (continuePlaying && !currentPlayer.hand->isEmpty()) {
                
             
                
                if (currentPlayer.getMaxNumChains() == 2 && currentPlayer.getNumCoins() >= 3){
                    char choice;
                                std::cout << currentPlayer.getName() << ", you can buy a third chain for 3 coins. Do you want to? (y/n): ";
                                std::cin >> choice;

                                if (choice == 'y' || choice == 'Y') {
                                    currentPlayer.buyThirdChain();
                                    std::cout << currentPlayer.getName() << " has purchased the right to form a third chain." << std::endl;
                                }
                }
                
                //Play the topmost card
                Card* topCard = currentPlayer.hand->play();
                std::cout << endl<<currentPlayer.getName() << " plays " << *topCard << " from their hand." << std::endl;

                // Try to add the card to an existing chain
                bool addedToChain = false;
                for (auto& chain : currentPlayer.chains) {
                    if (chain) {
                        try {
                            chain->addCard(topCard);  // Attempt to add card to the chain
                            addedToChain = true;
                            std::cout << "Added " << *topCard << " to an existing chain." << std::endl;
                            break;
                        } catch (const IllegalType&) {
                            // Card is incompatible; continue checking other chains
                        }
                    }
                }

                // Handle no matching chain
                if (!addedToChain) {
                    // If the maximum number of chains is reached, sell the first chain
                    if (currentPlayer.getNumChains() == currentPlayer.getMaxNumChains()) {
                        std::cout << "Max number of chains reached, must sell one." << std::endl;
                        // Prompt the player to sell a chain
                        if (!currentPlayer.chains.empty()) {
                            std::cout << "Available chains:" << std::endl;
                            for (size_t i = 0; i < currentPlayer.chains.size(); ++i) {
                                std::cout << i + 1 << ": " << *currentPlayer.chains[i] << std::endl; // Display chains with indices
                            }

                            int chainIndex = -1;
                            std::cout << "Enter the number of the chain you want to sell (1-" << currentPlayer.chains.size() << "): ";

                            // Ensure valid input
                            while (true) {
                                std::cin >> chainIndex;
                                if (chainIndex >= 1 && chainIndex <= static_cast<int>(currentPlayer.chains.size())) {
                                    break; // Valid index
                                }
                                std::cout << "Invalid choice. Please select a valid chain number (1-" << currentPlayer.chains.size() << "): ";
                            }

                            chainIndex--; // Convert to 0-based index
                            std::cout << "Selling chain " << chainIndex + 1 << "." << std::endl;

                            int coinsEarned = currentPlayer.chains[chainIndex]->sell();
                            currentPlayer += coinsEarned;
                            std::cout << currentPlayer.getName() << " earns " << coinsEarned << " coins by selling the chain." << std::endl;

                            // Remove and delete the sold chain
                            delete currentPlayer.chains[chainIndex];
                            currentPlayer.chains.erase(currentPlayer.chains.begin() + chainIndex);
                        }
                    }

                    // Create a new chain for the card
                    if (currentPlayer.getNumChains() < currentPlayer.getMaxNumChains()) {
                        Chain_Base* newChain = nullptr;

                        try {
                            // Dynamically determine the type of the card and create a matching chain
                            if (dynamic_cast<Blue*>(topCard)) {
                                newChain = new Chain<Blue>();
                            } else if (dynamic_cast<Chili*>(topCard)) {
                                newChain = new Chain<Chili>();
                            } else if (dynamic_cast<Stink*>(topCard)) {
                                newChain = new Chain<Stink>();
                            } else if (dynamic_cast<Green*>(topCard)) {
                                newChain = new Chain<Green>();
                            } else if (dynamic_cast<soy*>(topCard)) {
                                newChain = new Chain<soy>();
                            } else if (dynamic_cast<black*>(topCard)) {
                                newChain = new Chain<black>();
                            } else if (dynamic_cast<Red*>(topCard)) {
                                newChain = new Chain<Red>();
                            } else if (dynamic_cast<garden*>(topCard)) {
                                newChain = new Chain<garden>();
                            }

                            // Add the card to the new chain and push to chains
                            if (newChain) {
                                newChain->addCard(topCard);
                                currentPlayer.chains.push_back(newChain);
                                std::cout << "Started a new chain with " << *topCard << "." << std::endl;
                            } else {
                                // Error if card type cannot determine a chain
                                std::cerr << "Error: Unable to determine chain type for card " << *topCard << "." << std::endl;
                                delete newChain; // Clean up the new chain if created
                            }
                        } catch (const IllegalType&) {
                            // Handle case where card cannot be added to its own chain type
                            std::cerr << "Error: Failed to create a new chain for " << *topCard << "." << std::endl;
                            delete newChain; // Clean up the new chain
                        }
                    } else {
                        std::cout << "No matching chain and unable to create a new chain. The card is left unchained." << std::endl;
                    }
                }

                // Step 3: Option to repeat Step 2
                if (!currentPlayer.hand->isEmpty()) {
                    char choice;
                    std::cout <<"\n"<< currentPlayer;
                    std::cout << "\nDo you want to play the next card? (y/n): ";
                    std::cin >> choice;
                    continuePlaying = (choice == 'y' || choice == 'Y');
                } else {
                    continuePlaying = false; // No more cards to play
                }
            }


            // Step 4: Discard a card
            std::cout << currentPlayer.getName() << "'s Hand: ";
            currentPlayer.printHand(std::cout, true);

            // Prompt the player for the discard option
            char discardChoice;
            std::cout << "\nDo you want to discard a card? (y/n): ";
            std::cin >> discardChoice;

            if (discardChoice == 'y' || discardChoice == 'Y') {

                int discardIndex = -1;
                std::cout << "Enter the number of the card you want to discard (1-" << currentPlayer.hand->cards.size() << "): ";

                // Ensure valid input
                while (true) {
                    std::cin >> discardIndex;
                    if (discardIndex >= 1 && discardIndex <= static_cast<int>(currentPlayer.hand->cards.size())) {
                        break; // Valid index
                    }
                    std::cout << "Invalid choice. Please select a valid card number (1-" << currentPlayer.hand->cards.size() << "): ";
                }

                discardIndex--; // Convert to 0-based index

                // Discard the selected card
                Card* discardedCard = (*currentPlayer.hand)[discardIndex];
                table.discardPile += discardedCard;
                std::cout << "Discarded " << *discardedCard << " to the Discard Pile." << std::endl;
            } else {
                std::cout << "No card discarded." << std::endl;
            }

            // Step 5: Draw three cards from the deck to the TradeArea
            for (int i = 0; i < 3; ++i) {
                if (!table.deck.isEmpty()) {
                    table.tradeArea += table.deck.draw();
                }
            }
            std::cout << "Three cards drawn to the TradeArea." << std::endl;
            cout<<"Trade Area: "<<table.tradeArea<<endl<<endl;

            //Draw matching cards from Discard Pile to TradeArea
            while (!table.discardPile.isEmpty() && table.tradeArea.legal(table.discardPile.top())) {
                cout<<table.discardPile<<" added to Trade Area from Discard Pile."<<endl;
                table.tradeArea += table.discardPile.pickUp();
            }

            // Process remaining cards in the TradeArea
            std::cout << "Processing remaining cards in the TradeArea..." << std::endl<<table.tradeArea<<endl<<endl;

            for (auto it = table.tradeArea.area.begin(); it != table.tradeArea.area.end(); /* no increment here */) {
                Card* card = *it; // Dereference iterator to get the Card pointer
                bool addedToChain = false;

                // Attempt to add the card to an existing chain
                for (auto& chain : currentPlayer.chains) {
                    if (chain) {
                        try {
                            chain->addCard(card); // Attempt to add the card
                            addedToChain = true;
                            std::cout << "Added " << *card << " to an existing chain." << std::endl;
                            break;
                        } catch (const IllegalType&) {
                            // Card doesn't match this chain; try the next
                        }
                    }
                }

                // Handle no matching chain
                if (!addedToChain) {
                    std::cout << currentPlayer.getName() << " has no matching chain for " << *card << "." << std::endl<<endl;
                    
                    cout<<currentPlayer<<endl;

                    char choice;
                    std::cout << "Do you want to sell a chain to start a new one with this card? (y/n): ";
                    std::cin >> choice;

                    if (choice == 'y' || choice == 'Y') {
                        if (!currentPlayer.chains.empty()) {
                            // Display available chains
                            std::cout << "Available chains:" << std::endl;
                            for (size_t i = 0; i < currentPlayer.chains.size(); ++i) {
                                std::cout << i + 1 << ": " << *currentPlayer.chains[i] << std::endl; // Display chains with indices
                            }

                            int chainIndex = -1;
                            std::cout << "Enter the number of the chain you want to sell (1-" << currentPlayer.chains.size() << "): ";

                            // Ensure valid input
                            while (true) {
                                std::cin >> chainIndex;
                                if (chainIndex >= 1 && chainIndex <= static_cast<int>(currentPlayer.chains.size())) {
                                    break; // Valid index
                                }
                                std::cout << "Invalid choice. Please select a valid chain number (1-" << currentPlayer.chains.size() << "): ";
                            }

                            chainIndex--; // Convert to 0-based index
                            std::cout << "Selling chain " << chainIndex + 1 << "." << std::endl;

                            // Sell the selected chain
                            int coinsEarned = currentPlayer.chains[chainIndex]->sell();
                            currentPlayer += coinsEarned;
                            std::cout << currentPlayer.getName() << " earns " << coinsEarned << " coins by selling the chain." << std::endl;

                            // Remove and delete the sold chain
                            delete currentPlayer.chains[chainIndex];
                            currentPlayer.chains.erase(currentPlayer.chains.begin() + chainIndex);

                            // Create a new chain for the card
                            if (currentPlayer.getNumChains() < currentPlayer.getMaxNumChains()) {
                                Chain_Base* newChain = nullptr;

                                try {
                                    // Dynamically determine the type of the card and create a matching chain
                                    if (dynamic_cast<Blue*>(card)) {
                                        newChain = new Chain<Blue>();
                                    } else if (dynamic_cast<Chili*>(card)) {
                                        newChain = new Chain<Chili>();
                                    } else if (dynamic_cast<Stink*>(card)) {
                                        newChain = new Chain<Stink>();
                                    } else if (dynamic_cast<Green*>(card)) {
                                        newChain = new Chain<Green>();
                                    } else if (dynamic_cast<soy*>(card)) {
                                        newChain = new Chain<soy>();
                                    } else if (dynamic_cast<black*>(card)) {
                                        newChain = new Chain<black>();
                                    } else if (dynamic_cast<Red*>(card)) {
                                        newChain = new Chain<Red>();
                                    } else if (dynamic_cast<garden*>(card)) {
                                        newChain = new Chain<garden>();
                                    }

                                    if (newChain) {
                                        newChain->addCard(card); // Add the card to the new chain
                                        currentPlayer.chains.push_back(newChain);
                                        std::cout << "Started a new chain with " << *card << "." << std::endl;
                                        addedToChain = true; // Successfully added
                                    } else {
                                        std::cerr << "Error: Unable to determine chain type for card " << *card << "." << std::endl;
                                    }
                                } catch (const IllegalType&) {
                                    std::cerr << "Error: Failed to create a new chain for " << *card << "." << std::endl;
                                    delete newChain; // Clean up if necessary
                                }
                            }
                        }
                    } else {
                        // Leave the card in the Trade Area
                        std::cout << currentPlayer.getName() << " leaves " << *card << " in the Trade Area for the next player." << std::endl;
                        ++it;
                        continue; // Skip removal
                    }
                }

                // If the card was added to a chain, remove it from the Trade Area
                if (addedToChain) {
                    it = table.tradeArea.area.erase(it);
                }
            }






            // Step 6: Draw two cards into the player's hand
            std::cout << currentPlayer.getName() << " draws 2 cards from the deck and ends their turn." << std::endl;
            for (int i = 0; i < 2; ++i) {
                if (!table.deck.isEmpty()) {
                    *currentPlayer.hand += table.deck.draw();
                }
            }
        }
    }

    // Game over: Determine the winner
    std::string winnerName;
    if (table.win(winnerName)) {
        if (winnerName == "Tie") {
            std::cout << "No more cards left. The game is a tie!" << std::endl;
        } else {
            std::cout << "No more cards left. The winner is: " << winnerName << "!" << std::endl;
        }
    }
}


int main() {
    // Initialize the CardFactory
    CardFactory* cardFactory = CardFactory::getFactory();

    // Input the names of the two players
    std::string player1Name, player2Name;
    std::cout << "Enter the name of Player 1: ";
    std::getline(std::cin, player1Name);
    std::cout << "Enter the name of Player 2: ";
    std::getline(std::cin, player2Name);

    // Create a Table with the entered player names
    Table table(player1Name, player2Name, cardFactory);

    // Draw 5 cards for the Hand of each player
    for (int i = 0; i < 5; ++i) {
        if (!table.deck.isEmpty()) {
            *table.player1.hand += table.deck.draw();
        }
        if (!table.deck.isEmpty()) {
            *table.player2.hand += table.deck.draw();
        }
    }

    

    // Start the gameplay loop
    gameplayLoop(table, cardFactory);

    return 0;
}
