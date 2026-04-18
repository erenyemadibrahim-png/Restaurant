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
<<<<<<< HEAD

    // ── 2. generate 10 chefs ──
    // store in temp arrays so simulator can use them
    Chefs* csChefs[5];
    Chefs* cnChefs[5];
    for (int i = 0; i < 5; i++)
        csChefs[i] = new Chefs(i + 1, CS, 3.0f);
    for (int i = 0; i < 5; i++)
        cnChefs[i] = new Chefs(i + 6, CN, 2.0f);

    // ── 3. generate 500 OVC orders → pend_OVC ──
    //       generate 500 OVG orders → Pend_OVG
    for (int i = 1; i <= 500; i++) {
        Orders* ovc = new Orders(i, OVC, rand()%10+1, rand()%200+50);
        pend_OVC.enqueue(ovc);

<<<<<<< Updated upstream
        Orders* ovg = new Orders(i + 500, OVG, rand()%10+1, rand()%200+50);
        Pend_OVG.enqueue(ovg, rand()%100);
=======
    else
    {
        Back_Scooters.enqueue(S,-S->Totaldistance());
>>>>>>> f720c1dcfb6f3803cfb4bba5d61e938d562c9e04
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
<<<<<<< HEAD

    cout << "\nSimulation ended at timestep " << timestep << endl;
    cout << "Done: " << doneCount << " orders finished or cancelled" << endl;
=======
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
        else{////if it still has seats left and its shareable it stays in busy shareble list
            t->setfreeseats(seats+t->getfreeseats());
            if(t->getcapacity()==t->getfreeseats()){
                Free_Tables.enqueue(t,-t->getfreeseats());  //negative beacause priqueue is descending not ascending
            }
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
void Restaurant::pendingTOcooking(Orders* o){
}
void Restaurant::cookingTOready(Orders*o){
}
void Restaurant::readyTOinservice(Orders*o){

>>>>>>> Stashed changes
=======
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
>>>>>>> f720c1dcfb6f3803cfb4bba5d61e938d562c9e04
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
