#pragma once
#include "Chefs.h"
#include "Scooters.h"
#include "Tables.h"
#include "Defs.h"
#include <iostream>
using namespace std;
class Orders
{
    int ID, size, seats, duration;
    float price, distance;
    int TQ, TA, TR, TS, TF;
    OrderType type;
    bool canShare;
    Chefs *assignedChef;
    Scooters *assignedScooter;
    Tables *assignedTable;

public:
    // Orders constructor
    Orders(int id, OrderType t, int sz, float pr ,int Q,bool CanS,int numberOfSeats,int dur)
    : ID(id), size(sz), seats(numberOfSeats), duration(dur),
      price(pr), distance(0.0f),
      TQ(Q), TA(0), TR(0), TS(0), TF(0),
      type(t),
      canShare(CanS),
      assignedChef(nullptr), assignedScooter(nullptr), assignedTable(nullptr)
{}
  Orders(int id, OrderType t, int sz, float pr ,int Q, float Dis):
ID(id), size(sz), seats(0), duration(0),
      price(pr), distance(Dis),
      TQ(Q), TA(0), TR(0), TS(0), TF(0),
      type(t),
      canShare(false),
      assignedChef(nullptr), assignedScooter(nullptr), assignedTable(nullptr)
{}
Orders(int id, OrderType t, int sz, float pr ,int Q):
ID(id), size(sz), seats(0), duration(0),
      price(pr), distance(0),
      TQ(Q), TA(0), TR(0), TS(0), TF(0),
      type(t),
      canShare(false),
      assignedChef(nullptr), assignedScooter(nullptr), assignedTable(nullptr)
{}


// setters to fill in type-specific fields after construction
    void setDineIn(int s, int dur, bool share) {
    seats = s;
    duration = dur;
    canShare = share;
    }
    
    void setDelivery(float dist) {
    distance = dist;
    }
    int getTF()
    {
        return TF;
    }
    int getdistance()
    {
      return distance;
    }

    Chefs* getAssignedChef()const{return assignedChef;}
    void setAssignedChef(Chefs* c) { assignedChef = c; }
    int getID() const{return ID;}

    Scooters* getAssignedScooter() const { return assignedScooter; }
    void setAssignedScooter(Scooters* s) { assignedScooter = s; }

    OrderType getType() const { return type; }
    bool getCanshare()const { return canShare; }
    int getSeats()const { return seats; }
    Tables* getAssignedTable()const{return assignedTable;}
    void setAssignedTable(Tables*t){assignedTable=t;}

    bool getCanshare()const{return canShare;}

    OrderType getType() const { return type; }


    int getSeats()const{return seats;}

    // general print — for pending/ready lists (just ID is shown per spec)
    void printID(ostream& out) const {
    out << ID;
    }

    // cooking format — [orderID, chefID]
    void printCooking(ostream& out) const {
    out << "[" << ID << ", ";
    out << assignedChef->getID();
    out << "]";
}

// inservice format — [orderID, S/T + resourceID]
void printInService(ostream& out) const {
    out << "[" << ID << ", ";
    if (assignedScooter)
        out << "S" << assignedScooter->getID();
    else if (assignedTable)
        out << "T" << assignedTable->getID();
    else
        out << "?";
    out << "] ,";
}

// output FILE format — for finished orders
void printToFile(ostream& out) const {
    out << TF << " " << ID << " " << TQ << " "
        << TA << " " << TR << " " << TS << " "
        << (TA-TQ) << " "          // Ti part1
        << (TR-TA) << " "          // Tc
        << (TA-TQ)+(TS-TR) << " "  // Ti
        << (TR-TA)+(TA-TQ)+(TS-TR) // Tw
        << endl;
}


    
};

inline ostream& operator<<(ostream& out, Orders* o) {
    o->printID(out);
    return out;
}