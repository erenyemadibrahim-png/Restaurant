#pragma once
#include <iostream>
using namespace std;
class Tables
{
    int ID, capacity, freeSeats;
    bool isSharable;

    public:
    
    Tables(int id, int cap)
    : ID(id), capacity(cap), freeSeats(cap), isSharable(false)
{}








    void setIsSharable(bool s) { isSharable = s; }
    void resetSeats() { freeSeats = capacity; }

    int getfreeseats() const{return freeSeats;}
    int getID() const{return ID;}
    int getcapacity() const{return capacity;}
    void setfreeseats(int seat) { freeSeats = seat; }

    void setfreeseats(int seat) {freeSeats=seat;}






    void print(ostream& out) const {
    out << "[T" << ID
        << ", " << capacity
        << ", " << freeSeats << "]";
}
};

inline ostream& operator<<(ostream& out, Tables* t) {
    t->print(out);
    return out;
}