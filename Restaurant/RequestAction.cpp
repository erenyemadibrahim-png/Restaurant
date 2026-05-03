// RequestAction.cpp
#include "Action.h"
#include "Restaurant.h" 

void RequestAction::Act(Restaurant* pRest) {
    Orders* o = nullptr;

    if(type == COMBO) {
        o = new ComboOrder(OrderID, size, price, ActionTime, distance, numChefs, numScooters);
    }
    else if (type == ODG || type == ODN) {
        // dine-in constructor
        o = new Orders(OrderID, type, size, price, ActionTime, canShare, seats, duration);
    }
    else if (type == OVC || type == OVG || type == OVN) {
        // delivery constructor
        o = new Orders(OrderID, type, size, price, ActionTime, (float)distance);
    }
    else {
        // OT constructor
        o = new Orders(OrderID, type, size, price, ActionTime);
    }

    pRest->addPendingOrder(o);
}

void RequestAction::printAction(ostream& out) const {
    out << "[" << typetostring(type) << ", " << ActionTime << ", " << OrderID << "]";
}