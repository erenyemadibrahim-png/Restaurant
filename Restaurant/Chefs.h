#pragma once
#include "Defs.h"
#include <iostream>
using namespace std;
class Chefs
{
    int ID;
    ChefType type;
    int speed;
public:
    Chefs(int id=0, ChefType t=CN, int s=0) 
        : ID(id), type(t), speed(s) {}

    int getID()const{return ID;}
    ChefType getType(){return type;}

    int getSpeed() const {return speed;}


    void print(ostream& out) const {
    out << ID;  // spec only shows IDs
}
};

inline ostream& operator<<(ostream& out, Chefs* c) {
    c->print(out);
    return out;
}