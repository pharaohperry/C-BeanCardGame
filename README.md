# Bean Card Game (C++)

A console version of a bean-trading card game for two players, written in C++ for **CSI 2372: Advanced Programming Concepts with C++** at the University of Ottawa (Fall 2024).

Players plant bean cards in chains, trade cards through a shared trade area, and harvest chains for coins. The game runs in the terminal and plays through full turns, including trading and end-of-game scoring.

## Design

The code is split into classes, one per game concept:

| Class | Role |
| --- | --- |
| `Card`, `CardFactory` | Bean card types, created through a factory |
| `Deck`, `DiscardPile`, `Hand` | Card collections and how cards move between them |
| `Chain_Base`, `Chain` | Templated chains of one bean type that are planted and sold |
| `TradeArea` | Shared area where players offer and take cards |
| `Player`, `Table` | Player state and the overall game table |

Concepts used: inheritance and polymorphism, templates, operator overloading for printing game state, and dynamic memory management.

## Build and run

```bash
cd BeanCardGame
g++ -std=c++17 *.cpp -o beans
./beans
```

## Author

Mekhi Perry · [LinkedIn](https://linkedin.com/in/mekhi-perry-664280264) · [GitHub](https://github.com/pharaohperry)
