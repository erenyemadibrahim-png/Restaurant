// RequestAction.cpp
#include "Action.h"
#include "Restaurant.h"  // full include here is fine, no circular issue

void RequestAction::Act(Restaurant* pRest) {
    Orders* o = new Orders(OrderID, type, size, price,
                           seats, duration, canShare, distance);
    pRest->addPendingOrder(o);
}