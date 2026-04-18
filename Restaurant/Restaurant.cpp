// Restaurant.cpp
#include "Restaurant.h"
#include <cstdlib>
#include <ctime>
using namespace std;

void Restaurant::releaseScooter(Orders* o)
{
    Scooters* S = o->getAssignedScooter();
    S->Return(o->getdistance());
    if (S->Need_Maint())
    {
        Maint_Scooters.enqueue(S);
    }
    else
    {
        Back_Scooters.enqueue(S,-S->Totaldistance());
    }
    o->setAssignedScooter(NULL);
}
void Restaurant::assignscooter(Orders* o)
{
    Scooters *S= o->getAssignedScooter();
    int pri;
    if (!Free_Scooters.isEmpty())
    {
        Free_Scooters.dequeue(S,pri);
        o->setAssignedScooter(S);
    }
}

void Restaurant::assigntable(Orders* o) 
{
    if (!Free_Tables.isEmpty()) {
        Tables* t = Free_Tables.getBestFit(o->getSeats());
        o->setAssignedTable(t);
        t->setfreeseats(t->getcapacity() - o->getSeats());

        if (o->getCanshare() && t->getfreeseats() > 0) 
        {
            Busy_Sharable.enqueue(t, -(t->getfreeseats()));
        }
        else
        {
            Busy_NoShare.enqueue(t, 0);
        }
    }
}
void Restaurant::readyTOinservice(Orders* o)
{
    if (o->getType() == 0 || o->getType() == 1)
    {
        assignscooter(o);
    }
    else
    {
        assigntable(o);
    }
}
void Restaurant::inserviceTofinished(Orders* o)
{
    int pri;
    InServ_Orders.dequeue(o, pri);
    if (o->getType() == 3 || o->getType() == 4 || o->getType() == 5) {
        releaseScooter(o);
    }
    else if (o->getType() == 0 || o->getType() == 1) {
        Tables* t = o->getAssignedTable();
        releaseTable(t);
    }
    Finished_orders.enqueue(o);
}
void Restaurant::pendingTOcancelled(Orders* o)
{
    if (cook_Ords.CancelOrder(o->getID(), o))
    {
        if (o->getAssignedChef()) 
        {
            releaseChef(o->getAssignedChef());
        }
        Cancelled_orders.enqueue(o);
    }
}