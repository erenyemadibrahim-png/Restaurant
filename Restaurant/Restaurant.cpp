// Restaurant.cpp
#include "Restaurant.h"
#include <cstdlib>
#include <ctime>
using namespace std;



void Restaurant::assignchef(Orders*o){
    if (o->getType() == ODG || o->getType() == OVG) {
      if(!Free_CS.isEmpty()){
        Chefs* c; Free_CS.dequeue(c);
        o->setAssignedChef(c); 
        return;
    } }  /////checks whether theres free s chefs and if not this means if the order is ovg or odg it skips this time step
    if(o->getType()==ODG ||o->getType()==OVG){return;}

    //here we make sure that only normal orders reach this condition
    if(!Free_CN.isEmpty()){
        Chefs* c; Free_CN.dequeue(c);
        o->setAssignedChef(c); return;
    }
    if(o->getType()==OT || o->getType()==OVC){return;}//for ot it can only be assigned to normal chef so return
    if(!Free_CS.isEmpty()){
        Chefs* c; Free_CS.dequeue(c);
        o->setAssignedChef(c);   //for normal orders if cn is empty
        return;
    }

}

void Restaurant::releaseChef(Orders*o){
    Chefs*c=o->getAssignedChef();
    o->setAssignedChef(nullptr);
    if(c->getType()==CS) {Free_CS.enqueue(c); return;}    //checks for type of chef
    Free_CN.enqueue(c);
}

void Restaurant::releaseTable(Orders*o){
    Tables*t=o->getAssignedTable();     
    o->setAssignedTable(nullptr);

    int seats= o->getSeats();
    if(o->getCanshare()){
        if(t->getfreeseats()==0){  /////// if free seats is 0 this means table is full so we 
            ////know that it is in busy no share, after freeing table we check if its empty it goes to free if not it goes to busy can share
            Busy_NoShare.removeByID(t->getID());
            t->setfreeseats(seats+t->getfreeseats());
            if(t->getcapacity()==t->getfreeseats()){
                Free_Tables.enqueue(t,-t->getfreeseats());  //negative beacause priqueue is descending not ascending
                return;
            }
            else{
                Busy_Sharable.enqueue(t,-t->getfreeseats());
                return;
            }
        }
        
        else {  ////if it still has seats left and its shareable it stays in busy sharable list
            Busy_Sharable.removeByID(t->getID()); // remove old entry with stale priority
            t->setfreeseats(seats+t->getfreeseats());
            if(t->getcapacity()==t->getfreeseats()){
                Free_Tables.enqueue(t,-t->getfreeseats());  //negative because priqueue is descending not ascending
                return;
            }
            Busy_Sharable.enqueue(t,-t->getfreeseats()); //  enqueue with updated priority
            return;
        }

    }
    else{/////if order is not shareable it means its in the busy no share list so it must be removed and added to free 
        t->setfreeseats(seats+t->getfreeseats());
        Busy_NoShare.removeByID(t->getID());
        Free_Tables.enqueue(t,-t->getfreeseats());  //negative beacause priqueue is descending not ascending
                return;

    }
    
}




void Restaurant::assigntable(Orders* o) 
{
    Tables* t = nullptr;

    if(o->getCanshare())
    {
        // order can share: try sharable tables first, then free tables
        t = Busy_Sharable.getBestFit(o->getSeats());
        if(!t) t = Free_Tables.getBestFit(o->getSeats());
    }
    else
    {
        // order cannot share: only free tables
        t = Free_Tables.getBestFit(o->getSeats());
    }

    if(!t) return; // no table available, caller checks o->getAssignedTable() and waits

    o->setAssignedTable(t);
    t->setfreeseats(t->getfreeseats() - o->getSeats());

    if(o->getCanshare() && t->getfreeseats() > 0)
    {
        Busy_Sharable.enqueue(t, -t->getfreeseats()); // negative because priqueue is descending not ascending
    }
    else
    {
        Busy_NoShare.enqueue(t, 0); // full or non-sharable
    }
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

void Restaurant::pendingTOcooking()
{
    Orders* o = nullptr;

    if(!Pend_ODG.isEmpty() && !Free_CS.isEmpty()) Pend_ODG.dequeue(o);
    else if (!Pend_OVG.isEmpty() && !Free_CS.isEmpty()) { int pri; Pend_OVG.dequeue(o, pri); }
    else if (!Pend_ODN.isEmpty() && (!Free_CN.isEmpty() || !Free_CS.isEmpty())) Pend_ODN.dequeue(o);
    else if (!pend_OVC.isEmpty() && (!Free_CN.isEmpty() || !Free_CS.isEmpty())) pend_OVC.dequeue(o);
    else if (!Pend_OT.isEmpty()  && !Free_CN.isEmpty()) Pend_OT.dequeue(o);
    else if (!Pend_OVN.isEmpty() && !Free_CN.isEmpty()) Pend_OVN.dequeue(o);

    if(!o) return; // no pending order or no chef available

    Restaurant::assignchef(o);
    if(!o->getAssignedChef()) return; // chef assignment failed, order stays in pending
    cook_Ords.enqueue(o, 0); // Phase 2 will use actual cook finish timestep
}
void Restaurant::cookingTOready()
{
    if(cook_Ords.isEmpty()) return;
    Orders* o; int pri;
    cook_Ords.dequeue(o, pri);

    releaseChef(o); // release chef back to free list

    if(o->getType() == OT)  RDY_OT.enqueue(o);
    else if (o->getType() == ODG || o->getType() == ODN)  RDY_OD.enqueue(o);
    else RDY_ov.enqueue(o); // OVC, OVG, OVN
}
void Restaurant::readyTOinservice()
{
    // OT customer picks up straight to finished
    if(!RDY_OT.isEmpty()){
        Orders* o; RDY_OT.dequeue(o);
        Finished_orders.enqueue(o);
        return;
    }

    // OV assign scooter
    if(!RDY_ov.isEmpty() && !Free_Scooters.isEmpty()){
        Orders* o; RDY_ov.dequeue(o);
        assignscooter(o);
        if(!o->getAssignedScooter()){ RDY_ov.enqueue(o); return; } // no scooter, put back
        InServ_Orders.enqueue(o, 0); // Phase 2 will use actual finish timestep
        return;
    }

    // OD: assign table
    if(!RDY_OD.isEmpty()){
    Orders* o; RDY_OD.dequeue(o);
    assigntable(o);
    if(!o->getAssignedTable()){ RDY_OD.enqueue(o); return; } // no table, put back
    InServ_Orders.enqueue(o, 0);
    return;
}
}

void Restaurant::inserviceTofinished()
{
    if(InServ_Orders.isEmpty()) return;
    Orders* o; int pri;
    InServ_Orders.dequeue(o, pri);

    if(o->getType() == OVC || o->getType() == OVG || o->getType() == OVN){
        releaseScooter(o);
    }
    else if(o->getType() == ODG || o->getType() == ODN){
        releaseTable(o);
    }
    Finished_orders.enqueue(o);
}





void Restaurant::pendingTOcancelled(int id)
{
    Orders* o = nullptr;
    if(pend_OVC.CancelOrder(id, o)) // cancellation only for OVC 
    {
        Cancelled_orders.enqueue(o);
    }
}

void Restaurant::cookingTOcancelled(int id)
{
    Orders* o = nullptr;
    if(cook_Ords.CancelOrder(id, o))
    {
        releaseChef(o); // release chef back to free list
        Cancelled_orders.enqueue(o);
    }
}
void Restaurant::readyTOcancelled(int id)
{
    Orders* o = nullptr;
    if(RDY_ov.CancelOrder(id, o)) // cancellation only for OV ready 
    {
        Cancelled_orders.enqueue(o);
    }
}

