#pragma once 
#include "../Chefs.h"
#include "../Scooters.h"
#include "../Tables.h"
#include "../Defs.h"
#include "../Orders.h"
#include "Node.h"
#include "LinkedQueue.h"


class Pend_OVC : public LinkedQueue<Orders*> {
public:
    // searches by order ID, removes it, returns the pointer
    bool CancelOrder(int id, Orders*& found);
    Pend_OVC();
    ~Pend_OVC();
    void Print_OVC() const;
    int getCount() const;
};