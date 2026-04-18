// RequestAction.cpp
#include "Action.h"
#include "Restaurant.h"  // full include here is fine, no circular issue

void RequestAction::Act(Restaurant* pRest) {
    Orders* o = nullptr;

    if (type == ODG || type == ODN) {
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

void RequestAction::printAction() const {
    cout << "[" << typetostring(type) << ", " << ActionTime << ", " << OrderID << "]";
}