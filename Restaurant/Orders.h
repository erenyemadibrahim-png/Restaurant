#pragma once
#include "Chefs.h"
#include "Scooters.h"
#include "Tables.h"
#include "Defs.h"
#include <iostream>
using namespace std;
class Orders
{
protected:
    int ID, size, seats, duration;
    int price, distance;
    int TQ, TA, TR, TS, TF;
    OrderType type;
    bool canShare;
    Chefs *assignedChef;
    Scooters *assignedScooter;
    Tables *assignedTable;

public:
    Orders(int id, OrderType t, int sz, int pr ,int Q,bool CanS,int numberOfSeats,int dur)
    : ID(id), size(sz), seats(numberOfSeats), duration(dur),
      price(pr), distance(0.0f),
      TQ(Q), TA(0), TR(0), TS(0), TF(0),
      type(t),
      canShare(CanS),
      assignedChef(nullptr), assignedScooter(nullptr), assignedTable(nullptr)
      {}
  Orders(int id, OrderType t, int sz, int pr ,int Q, int Dis=0):
      ID(id), size(sz), seats(0), duration(0),
      price(pr), distance(Dis),
      TQ(Q), TA(0), TR(0), TS(0), TF(0),
      type(t),
      canShare(false),
      assignedChef(nullptr), assignedScooter(nullptr), assignedTable(nullptr)
      {}




    void setDineIn(int s, int dur, bool share) {
    seats = s;
    duration = dur;
    canShare = share;
    }
    
    void setDelivery(int dist) {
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
    int getTA(){
        return TA;
    }
    


    Chefs* getAssignedChef()const{return assignedChef;}
    void setAssignedChef(Chefs* c) { assignedChef = c; }
    int getID() const{return ID;}

    Scooters* getAssignedScooter() const { return assignedScooter; }
    void setAssignedScooter(Scooters* s) { assignedScooter = s; }


    OrderType getType() const { return type; }
    int getSize() const {return size;}
    int getprice() const{return price;}
    bool getCanshare()const { return canShare; }
    int getSeats()const { return seats; }
    Tables* getAssignedTable()const{return assignedTable;}
    void setAssignedTable(Tables*t){assignedTable=t;}
    int getDuration()const {return duration;}

    void setAssignmentTime(int t){TA=t;}
    void setReadyTime(int t){TR=t;}
    void setServiceStart(int t){TS=t;}
    void setFinishTime(int t){TF=t;}
    int getFinishTime() { return TF ; }
    int getRequestTime()const{return TQ;}
    int getReadyTime()const{return TR;}

    // general print — for pending/ready 
    void printID(ostream& out) const {
    out << ID;
    }

    // [orderID, chefID]
    void printCooking(ostream& out) const {
    out << "[" << ID << ", ";
    out << assignedChef->getID();
    out << "]";
}

// [orderID, S/T + resourceID]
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

// output FILE
void printToFile(ostream& out) const {
    out << TF << " " << ID << " " << TQ << " "
        << TA << " " << TR << " " << TS << " "
        << (TA-TQ) << " "          // Ti part1
        << (TR-TA) << " "          // Tc
        << (TA-TQ)+(TS-TR) << " "  // Ti
        << (TR-TA)+(TA-TQ)+(TS-TR) // Tw
        << endl;
}
//TF  ID  TQ  TA  TR  TS  Ti  TC  Tw  Tserv
int getTW(){
return (TR-TA)+(TA-TQ)+(TS-TR);
}
int getTI(){
return (TA-TQ)+(TS-TR);
}
int getTC(){
return (TR-TA);
}
int getTserv(){
return (TF-TS);
}
virtual ~Orders() {}
    
};

inline ostream& operator<<(ostream& out, Orders* o) {
    o->printID(out);
    return out;
}