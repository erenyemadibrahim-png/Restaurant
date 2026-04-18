// CancelAction.cpp
#include "Action.h"
#include "Restaurant.h"

void CancelAction::Act(Restaurant* pRest) {
    pRest->cancelOrderByID(OrderID);
}

void CancelAction::printAction(ostream& out) const {
    out << "(X, " << ActionTime << ", " << OrderID << ")";
}