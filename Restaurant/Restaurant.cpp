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
    Back_Scooters.peek(S, readyT);
    if(-readyT > timestep) return; // not back yet, wait
    Back_Scooters.dequeue(S, readyT);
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







void Restaurant::runRandomSim() {
    srand(time(0));
    int doneCount = 0;
    int totalOrders = 600;

    // ── 1. Generate 20 tables → Free_Tables ──
    for (int i = 1; i <= 20; i++) {
        int cap = (rand() % 8) + 2; // capacity 2-9
        Tables* t = new Tables(i, cap);
        Free_Tables.enqueue(t, -t->getfreeseats()); // negative because priqueue is descending not ascending
    }

    // ── 2. Generate chefs ──
    for (int i = 1; i <= 5; i++)
        Free_CS.enqueue(new Chefs(i, CS, 2.0f));
    for (int i = 6; i <= 10; i++)
        Free_CN.enqueue(new Chefs(i, CN, 3.0f));

    // ── 3. Generate 10 scooters → Free_Scooters ──
    for (int i = 1; i <= 10; i++) {
        Scooters* s = new Scooters(i, 150.0f, 8, 3);
        Free_Scooters.enqueue(s, -s->Totaldistance()); // negative because priqueue is descending not ascending
    }

    // ── 4. Generate 600 orders as Action objects → Actions_List ──
    OrderType types[] = { ODG, ODN, OT, OVC, OVG, OVN };

    for (int i = 1; i <= totalOrders; i++) {
        OrderType typ = types[rand() % 6];
        int size     = rand() % 10 + 1;
        int price    = rand() % 200 + 50;
        int seats    = rand() % 6 + 1;
        int duration = rand() % 10 + 1;
        bool share   = rand() % 2;
        int distance = rand() % 500 + 100;

        Action* a = new RequestAction(i, i, typ, size, price,
                                      seats, duration, share, distance);
        Actions_List.enqueue(a);

        // randomly add cancel actions for some OVC orders
        if (typ == OVC && rand() % 5 == 0) {
            Action* cancel = new CancelAction(i + rand() % 20 + 1, i);
            Actions_List.enqueue(cancel);
        }
    }

    int timestep = 0;

    while (doneCount < totalOrders) {
        timestep++;
        cout << "\nTimestep: " << timestep << endl;

        // ── Execute all actions at this timestep ──
        Action* a = nullptr;
        while (!Actions_List.isEmpty()) {
            Actions_List.peek(a);
            if (a->getActionTime() != timestep) break; // remaining actions are for future timesteps
            Actions_List.dequeue(a);
            a->Act(this); // RequestAction → addPendingOrder, CancelAction → cancelOrderByID
            delete a;
        }

        // ── Step 3.1: Pending → Cooking (30 times) ──
        for (int i = 0; i < 30; i++)
            pendingTOcooking();

        // ── Step 3.2: Cooking → Ready (75% chance, 15 times) ──
        for (int i = 0; i < 15; i++)
            if (rand() % 100 < 75) cookingTOready();

        // ── Step 3.3: Ready → In-Service (10 times) ──
        for (int i = 0; i < 10; i++)
            readyTOinservice();

        // ── Step 3.4: Cancel from Pend_OVC ──
        pendingTOcancelled(rand() % totalOrders + 1);

        // ── Step 3.5: Cancel from RDY_OV ──
        readyTOcancelled(rand() % totalOrders + 1);

        // ── Step 3.6: Cancel from cook_Ords ──
        cookingTOcancelled(rand() % totalOrders + 1);

        // ── Step 3.7: In-Service → Finished (25%) ──
        if (rand() % 100 < 25)
            inserviceTofinished();

        // ── Step 3.8: Back_Scooters → Free or Maintenance (50%) ──
        if (rand() % 2 == 0)
            backTOfree(0); // Phase 2 will pass actual timestep

        // ── Step 3.9: Maintenance → Free (50%) ──
        if (rand() % 2 == 0)
            maintTOfree();

        // update doneCount
        doneCount = Finished_orders.getCount() + Cancelled_orders.getCount();

                // ── Step 3.10: Print all lists ──
        ui.printPending(pend_OVC, Pend_OT, Pend_OVN, Pend_OVG, Pend_ODG, Pend_ODN);
        ui.printCookOrds(cook_Ords);
        ui.printReady(RDY_ov, RDY_OD, RDY_OT);
        ui.printFreeTables(Free_Tables);
        ui.printFree_Scooters(Free_Scooters);
        ui.printBack_Scooters(Back_Scooters);
        ui.printMaint_Scooters(Maint_Scooters);
        ui.printInserviseOrds(InServ_Orders);
        ui.printAvalibale_ChefsID(Free_CS, Free_CN);
        ui.printCancelled_orders(Cancelled_orders);
        ui.printFinished_orders(Finished_orders);
        ui.waitForKey();
    }

    cout << "\nSimulation ended at timestep " << timestep << endl;
    cout << "Total done: " << doneCount << endl;
}