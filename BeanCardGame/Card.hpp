#ifndef CARD_H
#define CARD_H

#include <iostream>
#include <string>
using namespace std;

class Card {
public:
    virtual ~Card() = default;

    virtual int getCardsPerCoin(int coins) const = 0;
    virtual std::string getName() const = 0;
    virtual void print(ostream& out) const = 0;

    // Virtual friend for stream insertion
    friend ostream& operator<<(ostream& out, const Card& card) {
        card.print(out);
        return out;
    }
};

class Blue : public Card {
public:
    int getCardsPerCoin(int numOfCoins) const override {
        if (numOfCoins < 4) return 0;
        else if (numOfCoins <= 5) return 1;
        else if (numOfCoins <= 7) return 2;
        else if (numOfCoins <= 9) return 3;
        else return 4;
    }

    string getName() const override { return "Blue"; }

    void print(ostream& out) const override { out << "B"; }
};

class Chili : public Card {
public:
    int getCardsPerCoin(int numOfCoins) const override {
        if (numOfCoins < 3) return 0;
        else if (numOfCoins <= 5) return 1;
        else if (numOfCoins <= 7) return 2;
        else if (numOfCoins <= 8) return 3;
        else return 4;
    }

    string getName() const override { return "Chili"; }

    void print(ostream& out) const override { out << "C"; }
};

class Stink : public Card {
public:
    int getCardsPerCoin(int numOfCoins) const override {
        if (numOfCoins < 3) return 0;
        else if (numOfCoins <= 4) return 1;
        else if (numOfCoins <= 6) return 2;
        else if (numOfCoins <= 7) return 3;
        else return 4;
    }

    string getName() const override { return "Stink"; }

    void print(ostream& out) const override { out << "S"; }
};

class Green : public Card {
public:
    int getCardsPerCoin(int numOfCoins) const override {
        if (numOfCoins < 3) return 0;
        else if (numOfCoins <= 3) return 1;
        else if (numOfCoins <= 5) return 2;
        else if (numOfCoins <= 6) return 3;
        else return 4;
    }

    string getName() const override { return "Green"; }

    void print(ostream& out) const override { out << "G"; }
};

class soy : public Card {
public:
    int getCardsPerCoin(int numOfCoins) const override {
        if (numOfCoins < 2) return 0;
        else if (numOfCoins <= 3) return 1;
        else if (numOfCoins <= 5) return 2;
        else if (numOfCoins <= 6) return 3;
        else return 4;
    }

    string getName() const override { return "soy"; }

    void print(ostream& out) const override { out << "s"; }
};

class black : public Card {
public:
    int getCardsPerCoin(int numOfCards) const override {
        if (numOfCards < 2) return 0;
        else if (numOfCards <= 3) return 1;
        else if (numOfCards <= 5) return 2;
        else if (numOfCards <= 6) return 3;
        else return 4;
    }

    string getName() const override { return "black"; }

    void print(ostream& out) const override { out << "b"; }
};

class Red : public Card {
public:
    int getCardsPerCoin(int numOfCoins) const override {
        if (numOfCoins < 2) return 0;
        else if (numOfCoins <= 2) return 1;
        else if (numOfCoins <= 3) return 2;
        else if (numOfCoins <= 4) return 3;
        else return 4;
    }

    string getName() const override { return "Red"; }

    void print(ostream& out) const override { out << "R"; }
};

class garden : public Card {
public:
    int getCardsPerCoin(int numOfCoins) const override {
        if (numOfCoins < 2) return 0;
        else if (numOfCoins <= 2) return 2;
        else return 3;
    }

    string getName() const override { return "garden"; }

    void print(ostream& out) const override { out << "g"; }
};



#endif
