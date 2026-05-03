// Action.h
#pragma once
#include "Defs.h"
#include "Orders.h"
#include <iostream>
using namespace std;
class Restaurant; 

class Action {
protected:
    int ActionTime;
    int OrderID;
public:
    Action(int time, int id) : ActionTime(time), OrderID(id) {}
    virtual void Act(Restaurant* pRest) = 0;
    virtual void printAction(ostream& out) const = 0;
    int getActionTime() const { return ActionTime; }
    int getOrderID() const { return OrderID; }
    virtual ~Action() {};
    
};
inline ostream& operator<<(ostream& out, Action* A) {
    A->printAction(out);
    return out;
}

class RequestAction : public Action {
    OrderType type;
    int size, price;
    int seats, duration;
    bool canShare;
    int distance;
    int numChefs;    // COMBO 
    int numScooters; // COMBO 

public:
    
     RequestAction(int time, int id, OrderType t, int sz, int pr,
                  int seats=0, int duration=0, bool canShare=false,
                  int distance=0, int nChefs=0, int nScooters=0)
        : Action(time, id), type(t), size(sz), price(pr),
          seats(seats), duration(duration), canShare(canShare),
          distance(distance), numChefs(nChefs), numScooters(nScooters) {}


    OrderType getOrderType() { return type; }
    void printAction(ostream& out) const override;
    void Act(Restaurant* pRest) override;
};

class CancelAction : public Action {
public:
    CancelAction(int time, int id) : Action(time, id) {}
    void Act(Restaurant* pRest) override;
    void printAction(ostream& out) const override;
};
