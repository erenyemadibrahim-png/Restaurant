#pragma once 
#include "../Chefs.h"
#include "../Scooters.h"
#include "../Tables.h"
#include "../Defs.h"
#include "../Orders.h"
#include "Node.h"
#include "LinkedQueue.h"
class RDY_OV:public LinkedQueue <Orders*> {
    public:
    RDY_OV ();
   bool CancelOrder(int id, Orders*& found);
    void Print() const;
    ~RDY_OV ();
};