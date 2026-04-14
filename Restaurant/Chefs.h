#pragma once
#include "Defs.h"
#include <iostream>
using namespace std;
class Chefs
{
    int ID;
    ChefType type;
    float speed;
public:
    Chefs(int id, ChefType t, float s) 
        : ID(id), type(t), speed(s) {}

















    int getID()const{return ID;}






    void printID(ostream& out) const {
    out << ID;
}

    void print(ostream& out) const {
    out << ID;  // spec only shows IDs
}
};

inline ostream& operator<<(ostream& out, Chefs* c) {
    c->print(out);
    return out;
}