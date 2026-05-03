// Defs.h
#ifndef DEFS_H
#define DEFS_H
#include <iostream>
using namespace std;
#include <string>

enum OrderType {
    ODG, ODN, OT, OVC, OVN, OVG, COMBO
};

inline string typetostring(OrderType t) {
    if(t == ODG) return "ODG";
    else if(t == ODN) return "ODN";
    else if(t == OT)  return "OT";
    else if(t == OVC) return "OVC";
    else if(t == OVN) return "OVN";
    else              return "OVG";
}

enum ChefType {
    CS, CN
};


const int MAX_TABLES = 100;

#endif