#pragma once
#include <iostream>
using namespace std;
class Tables
{
    int ID, capacity, freeSeats;
    bool isSharable;

    public:
    Tables(int id, int cap)
    : ID(id), capacity(cap), freeSeats(cap), isSharable(false){}

    void setIsSharable(bool s);
    void resetSeats();

    int getfreeseats() const;
    int getID() const;
    int getcapacity() const;
    void setfreeseats(int seat);

    void print(ostream& out) const;
};

inline ostream& operator<<(ostream& out, Tables* t) {
    t->print(out);
    return out;
}