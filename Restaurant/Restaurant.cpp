// Restaurant.cpp
#include "Restaurant.h"
#include <cstdlib>
#include <ctime>
using namespace std;

void Restaurant::runRandomSim() {
    srand(time(0));

    // ── 1. generate 20 tables and push to Free_Tables ──
    for (int i = 1; i <= 20; i++) {
        int cap = (rand() % 8) + 2;  // capacity 2-9
        Tables* t = new Tables(i, cap);
        Free_Tables.enqueue(t, t->getfreeseats());
    }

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
    }
    // ── 4. Generate 10 Scooters ──
    for (int i = 1; i <= 10; i++) {
        Scooters* s = new Scooters(i, 10.0f, 5, 3.0f); // بيانات افتراضية للـ Random
        Free_Scooters.enqueue(s, s->Totaldistance());
    }

    // ── cancelled and finished temp queues (teammates' lists) ──
    // for now just use plain priQueue to avoid dependency
 
    int timestep = 0;
    int totalOrders = 1000;  // 500 OVC + 500 OVG
    int doneCount = 0;

    while (doneCount < totalOrders) {
        timestep++;
        cout << "\nCurrent Timestep: " << timestep << endl;

        // ── 3.1 pending → cooking (up to 30 times) ──
        for (int i = 0; i < 30; i++) {
            // try OVC first
            Orders* o = nullptr;
            if (!pend_OVC.isEmpty()) {
                pend_OVC.dequeue(o);
                // assign random chef
                o->setAssignedChef(cnChefs[rand() % 5]);
                cook_Ords.enqueue(o, rand() % 100);
            }
            // try OVG
            else {
                int pri;
                Orders* ovg = nullptr;
                if (!Pend_OVG.isEmpty()) {
                    Pend_OVG.dequeue(ovg, pri);
                    ovg->setAssignedChef(csChefs[rand() % 5]);
                    cook_Ords.enqueue(ovg, rand() % 100);
                }
            }
        }
        // ── 3.2 cooking → Ready (75% chance, 15 times) ──
        for (int i = 0; i < 15; i++) {
            if (rand() % 100 < 75) {
                Orders* cooked = nullptr;
                int pri;
                if (cook_Ords.dequeue(cooked, pri))
                    InServ_Orders.enqueue(cooked, rand() % 100);
            }
        }
        for (int i = 0; i < 15; i++) {
            if (rand() % 100 < 75) {
                Orders* cooked = nullptr;
                int pri;
                Scooters* s = nullptr;
                int spri;
                if (cook_Ords.dequeue(cooked, pri))
                {
                    if (cooked->getType() == OVG || cooked->getType() == OVC)
                    {
                        if (!Free_Scooters.isEmpty())
                        {
                            Free_Scooters.dequeue(s, spri);

                            cooked->setAssignedScooter(s);
                            int timetaken = cooked->getdistance() * 2 / s->getSpeed();
                            s->Return(cooked->getdistance());
                            Back_Scooters.enqueue(s, timestep + timetaken);
                            InServ_Orders.enqueue(cooked, timestep);
                        }
                        else
                        {
                            cook_Ords.enqueue(cooked, pri);
                        }
                        Scooters* sBack = nullptr;
                        int readyT;
                        while (Back_Scooters.peek(sBack, readyT) && readyT <= timestep) {
                            Back_Scooters.dequeue(sBack, readyT);
                            Free_Scooters.enqueue(sBack, sBack->Totaldistance());
                        }
                    }
                }
            }
        }
 

        // ── 3.3 inservice → finished (25% chance) ──
        if (rand() % 100 < 25) {
            Orders* served = nullptr;
            int pri;
            if (InServ_Orders.dequeue(served, pri)) {
                Finished_orders.enqueue(served);
                doneCount++;
            }
        }

        // ── 3.4 cancel from pend_OVC ──
        Orders* found = nullptr;
        int randID = rand() % 500 + 1;
        if (pend_OVC.CancelOrder(randID, found)) {
            Cancelled_orders.enqueue(found);
            doneCount++;
        }

        // ── 3.5 cancel from cook_Ords ──
        Orders* foundCook = nullptr;
        int randID2 = rand() % 1000 + 1;
        if (cook_Ords.CancelOrder(randID2, foundCook)) {
            Cancelled_orders.enqueue(foundCook);
            doneCount++;
        }

        // ── 3.6 tables: free → busy_sharable ──
        Tables* t = Free_Tables.getBestFit(rand() % 6 + 1);
        if (t) {
            t->setIsSharable(true);
            Busy_Sharable.enqueue(t, t->getfreeseats());
        }
        
        

        // ── 3.7 busy_sharable → free (50% chance) ──
        if (rand() % 2 == 0) {
            Tables* bt = nullptr;
            int pri;
            if (Busy_Sharable.dequeue(bt, pri)) {
                bt->resetSeats();  // restore free seats
                Free_Tables.enqueue(bt, bt->getfreeseats());
            }
        }
        
        // ── print your lists ──
        ui.printPending(pend_OVC, Pend_OT, Pend_OVN);
        ui.printCookOrds(cook_Ords);
        ui.printFreeTables(Free_Tables);
        ui.printBusySharable(Busy_Sharable);
        ui.printBusyNoShare(Busy_NoShare);
        ui.printFree_Scooters(Free_Scooters);
        ui.printBack_Scooters( Back_Scooters);
        ui.printMaint_Scooters(Maint_Scooters);
        ui.printCancelled_orders(Cancelled_orders);
        ui.printFinished_orders(Finished_orders);
        ui.waitForKey();
    }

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
}