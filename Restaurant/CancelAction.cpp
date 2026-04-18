// CancelAction.cpp
#include "Action.h"
#include "Restaurant.h"

void CancelAction::Act(Restaurant* pRest) {
    pRest->cancelOrderByID(OrderID);
}

void CancelAction::printAction() const {
    cout << "(OVC, " << ActionTime << ", " << OrderID << ")";
}