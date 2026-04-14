// Defs.h
#ifndef DEFS_H
#define DEFS_H
#include <iostream>
using namespace std;
#include <string>

enum OrderType {
    ODG, ODN, OT, OVC, OVN, OVG
};

inline string typetostring(OrderType t){
    if(t==0) return "ODG";
    else if(t==1) return "ODN";
    else if(t==2) return "OT";
    else if(t==3) return "OVC";
    else if(t==4) return "OVN";
    else return "OVG";
}

enum ChefType {
    CS, CN
};

// any other enums or global constants go here too
// e.g.
const int MAX_TABLES = 100;

#endif