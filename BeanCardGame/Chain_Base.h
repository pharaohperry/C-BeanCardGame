#ifndef CHAIN_BASE_HPP
#define CHAIN_BASE_HPP

#include <iostream>

class Chain_Base {
public:
    virtual ~Chain_Base() = default;

    // Pure virtual functions for derived template Chain<T>
    virtual int sell() const = 0;
    virtual void print(std::ostream& os) const = 0;
    virtual bool isEmpty() const = 0;
    virtual void addCard(Card* card) = 0;

    // Overload insertion operator
    friend std::ostream& operator<<(std::ostream& os, const Chain_Base& chain) {
        chain.print(os);
        return os;
    }
};

#endif
