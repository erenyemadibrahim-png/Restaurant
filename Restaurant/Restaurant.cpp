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
    if (Free_Scooters.isEmpty()) return;
    Scooters *S;
    int pri;
    
    Free_Scooters.dequeue(S,pri);
    o->setAssignedScooter(S);
    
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

void Restaurant::backTOfree(int timestep)
{
    if(Back_Scooters.isEmpty()) return;
    Scooters* S; int readyT;
    Back_Scooters.dequeue(S, readyT); // in Phase 1 just release, no time check needed
    if(S->Need_Maint())
        Maint_Scooters.enqueue(S);
    else
        Free_Scooters.enqueue(S, -S->Totaldistance());
}

void Restaurant::maintTOfree()
{
    if(Maint_Scooters.isEmpty()) return;
    Scooters* S;
    Maint_Scooters.dequeue(S);
    S->AfterMaint(); // reset maintenance counter
    Free_Scooters.enqueue(S, -S->Totaldistance()); // negative because priqueue is descending not ascending
}


void Restaurant::addPendingOrder(Orders* o)
{
    switch(o->getType()) {
        case ODG: Pend_ODG.enqueue(o); break;
        case ODN: Pend_ODN.enqueue(o); break;
        case OT:  Pend_OT.enqueue(o);  break;
        case OVC: pend_OVC.enqueue(o); break;
        case OVN: Pend_OVN.enqueue(o); break;
        case OVG: Pend_OVG.enqueue(o, rand() % 100); break; // Phase 2 will use actual priority equation
    }
}

void Restaurant::cancelOrderByID(int id)
{
    // per spec: cancellation only for OVC
    Orders* o = nullptr;
    if(pend_OVC.CancelOrder(id, o)){
        pendingTOcancelled(id); return;
    }
    if(cook_Ords.CancelOrder(id, o)){
        cookingTOcancelled(id); return;
    }
    if(RDY_ov.CancelOrder(id, o)){
        readyTOcancelled(id); return;
    }
}











///////run random sim function



void Restaurant::runRandomSim() {
    srand(time(0));
    int doneCount = 0;
    int totalOrders = 500;

    // ── 1. Generate 20 tables → Free_Tables ──
    for (int i = 1; i <= 20; i++) {
        int cap = (rand() % 8) + 2;
        Tables* t = new Tables(i, cap);
        Free_Tables.enqueue(t, -t->getfreeseats());
    }

    // ── 2. Generate chefs ──
    for (int i = 1; i <= 2; i++)
        Free_CS.enqueue(new Chefs(i, CS, 2.0f));
    for (int i = 3; i <= 5; i++)
        Free_CN.enqueue(new Chefs(i, CN, 3.0f));

    // ── 3. Generate 10 scooters ──
    for (int i = 1; i <= 10; i++)
        Free_Scooters.enqueue(new Scooters(i, 150.0f, 8, 3), i);

    // ── 4. Generate 500 orders ──
    OrderType types[] = { ODG, ODN, OT, OVC, OVG, OVN };
    for (int i = 1; i <= totalOrders; i++) {
        OrderType typ = types[rand() % 6];
        int size     = rand() % 10 + 1;
        int price    = rand() % 200 + 50;
        int seats    = rand() % 6 + 1;
        int duration = rand() % 10 + 1;
        bool share   = rand() % 2;
        int distance = rand() % 500 + 100;

        Orders* o = nullptr;
        if (typ == ODG || typ == ODN)
            o = new Orders(i, typ, size, price, 0, share, seats, duration);
        else if (typ == OVC || typ == OVG || typ == OVN)
            o = new Orders(i, typ, size, price, 0, (float)distance);
        else
            o = new Orders(i, typ, size, price, 0);

        addPendingOrder(o);
    }

    // ── 5. Populate Actions_List ──
    for (int i = 1; i <= 20; i++) {
        OrderType t = types[rand() % 6];
        Actions_List.enqueue(new RequestAction(i, i, t, rand()%10+1, rand()%200+50));
    }
    for (int i = 1; i <= 5; i++)
        Actions_List.enqueue(new CancelAction(i, rand()%500+1));

    int timestep = 0;

    while (doneCount < totalOrders) {
        timestep++;
        cout << "\nTimestep: " << timestep << endl;

        // ── 3.1: Randomly rotate pending lists → cooking (3 per step) ──
        for (int i = 0; i < 3; i++) {
            int r = rand() % 6;
            Orders* o = nullptr;
            int pri;

            if      (r == 0 && !Pend_ODG.isEmpty()) Pend_ODG.dequeue(o);
            else if (r == 1 && !Pend_ODN.isEmpty()) Pend_ODN.dequeue(o);
            else if (r == 2 && !pend_OVC.isEmpty()) pend_OVC.dequeue(o);
            else if (r == 3 && !Pend_OT.isEmpty())  Pend_OT.dequeue(o);
            else if (r == 4 && !Pend_OVN.isEmpty()) Pend_OVN.dequeue(o);
            else if (r == 5 && !Pend_OVG.isEmpty()) Pend_OVG.dequeue(o, pri);

            if (!o) { pendingTOcooking(); continue; } // fallback to normal logic

            assignchef(o);
            if (!o->getAssignedChef()) { addPendingOrder(o); continue; }
            cook_Ords.enqueue(o, 0);
        }

        // ── 3.2: Cooking → Ready (30% chance, only after timestep 3) ──
        if (timestep > 3) {
            for (int i = 0; i < 15; i++)
                if (rand() % 100 < 30)
                    cookingTOready();
        }

        // ── 3.3: Ready → In-Service (10 times) ──
        for (int i = 0; i < 10; i++)
            readyTOinservice();

        // ── 3.4: Cancel from Pend_OVC ──
        pendingTOcancelled(rand() % totalOrders + 1);

        // ── 3.5: Cancel from RDY_OV ──
        readyTOcancelled(rand() % totalOrders + 1);

        // ── 3.6: Cancel from Cook_Ords ──
        cookingTOcancelled(rand() % totalOrders + 1);

        // ── 3.7: In-Service → Finished (80% chance, 10 times) ──
        for (int i = 0; i < 10; i++)
            if (rand() % 100 < 80)
                inserviceTofinished();

        // ── 3.8: Back → Free or Maintenance ──
        if (rand() % 2 == 0)
            backTOfree(timestep);

        // ── 3.9: Maintenance → Free ──
        if (rand() % 2 == 0)
            maintTOfree();

        doneCount = Finished_orders.getCount() + Cancelled_orders.getCount();

        // ── 3.10: Print all lists ──
        ui.printActions(Actions_List);
        ui.printPending(pend_OVC, Pend_OT, Pend_OVN, Pend_OVG, Pend_ODG, Pend_ODN);
        ui.printAvalibale_ChefsID(Free_CS, Free_CN);
        ui.printCookOrds(cook_Ords);
        ui.printReady(RDY_ov, RDY_OD, RDY_OT);
        ui.printFree_Scooters(Free_Scooters);
        ui.printFreeTables(Free_Tables);
        ui.printInserviseOrds(InServ_Orders);
        ui.printMaint_Scooters(Maint_Scooters);
        ui.printBack_Scooters(Back_Scooters);
        ui.printCancelled_orders(Cancelled_orders);
        ui.printFinished_orders(Finished_orders);
        ui.waitForKey();
    }

    cout << "\nSimulation ended at timestep " << timestep << endl;
    cout << "Total done: " << doneCount << "/" << totalOrders << endl;
}