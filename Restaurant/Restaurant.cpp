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

void Restaurant::pendingTOcooking(Orders* o){
}
void Restaurant::cookingTOready(Orders*o){
}
void Restaurant::readyTOinservice(Orders*o)
{
    if (o->getType() == OVC || o->getType() == OVG || o->getType() == OVN)
    {
        assignscooter(o);
        if(!o->getAssignedScooter()) return; // no scooter available stay in ready
        InServ_Orders.enqueue(o, 0);  ///priority is 0 for phase 1.2
        return;
    }
    // ODG, ODN
    assigntable(o);
    if(!o->getAssignedTable()) return; // no table available stay in ready
    InServ_Orders.enqueue(o, 0);
}

void Restaurant::inserviceTofinished(Orders* o)
{
    int pri;
    InServ_Orders.dequeue(o, pri);
    if (o->getType() == 3 || o->getType() == 4 || o->getType() == 5) {
        releaseScooter(o);
    }
    else if (o->getType() == 0 || o->getType() == 1) {

        releaseTable(o);
    }
    Finished_orders.enqueue(o);
}





void Restaurant::pendingTOcancelled(Orders* o)
{
    if (cook_Ords.CancelOrder(o->getID(), o))
    {
        if (o->getAssignedChef()) 
        {
            releaseChef(o);
        }
        Cancelled_orders.enqueue(o);
    }
}



void Restaurant::cookingTOcancelled(Orders* o){
}

