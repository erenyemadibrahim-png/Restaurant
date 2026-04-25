#include "Tables.h"






void Tables::setIsSharable(bool s) { isSharable = s; }
void Tables::resetSeats() { freeSeats = capacity; }
int Tables::getfreeseats() const{return freeSeats;}
int Tables::getID() const{return ID;}
int Tables::getcapacity() const{return capacity;}
void Tables::setfreeseats(int seat) { freeSeats = seat; }
void Tables::print(ostream& out) const {
    out << "[T" << ID
        << ", " << capacity
        << ", " << freeSeats << "]";}