// Restaurant.cpp
#include "Restaurant.h"
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <fstream>
#include <iostream>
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
    if(o->getType() == COMBO) {
        ComboOrder* co = dynamic_cast<ComboOrder*>(o);
        Chefs** chefs = co->getAssignedChefs();
        int n = co->getNumChefsAssigned();
        for(int i = 0; i < n; i++) {
            if(chefs[i]->getType() == CS) Free_CS.enqueue(chefs[i]);
            else Free_CN.enqueue(chefs[i]);
        }
        co->saveCounts();
        co->clearChefs();
        return;
    }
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

    if(o->getCanshare()){
        // order can share try sharable tables first, then free tables
        t = Busy_Sharable.getBestFit(o->getSeats());
        if(!t) t = Free_Tables.getBestFit(o->getSeats());
    }
    else{
        // order cannot share only free tables
        t = Free_Tables.getBestFit(o->getSeats());
    }

    if(!t) return; // no table available, check o->getAssignedTable() and wait

    o->setAssignedTable(t);
    t->setfreeseats(t->getfreeseats() - o->getSeats());

    if(o->getCanshare() && t->getfreeseats() > 0) Busy_Sharable.enqueue(t, -t->getfreeseats()); // negative because priqueue is descending not ascending
    else Busy_NoShare.enqueue(t, 0); // full or non-sharable
    
}

void Restaurant::releaseScooter(Orders* o)
{


    if(o->getType() == COMBO) {
        ComboOrder* co = dynamic_cast<ComboOrder*>(o);
        Scooters** scooters = co->getAssignedScooters();
        int n = co->getNumScootersAssigned();
        for(int i = 0; i < n; i++) {
            scooters[i]->Return(co->getdistance());
            if(scooters[i]->Need_Maint())
                Maint_Scooters.enqueue(scooters[i]);
            else
                Back_Scooters.enqueue(scooters[i], -scooters[i]->Totaldistance());
        }
        co->saveCounts();
        co->clearScooters();
        return;
    }

    Scooters* S = o->getAssignedScooter();
    S->Return(o->getdistance());
    if (S->Need_Maint())
    {
        Maint_Scooters.enqueue(S);
    }
    else
    {
        int returnTime = o->getFinishTime() + o->getdistance() / S->getSpeed(); Back_Scooters.enqueue(S, -returnTime);
    }
    o->setAssignedScooter(NULL);
}

void Restaurant::assignscooter(Orders* O)
{
    if(Free_Scooters.isEmpty()) return;
    Scooters* S = nullptr;
    int pri;
    Free_Scooters.dequeue(S, pri);
    O->setAssignedScooter(S);
}

void Restaurant::assignscooterCombo(ComboOrder* co) {
    int needed = co->getNumScootersNeeded();
    for(int i = 0; i < needed; i++) {
        Scooters* S = nullptr;
        int pri;
        Free_Scooters.dequeue(S, pri);
        co->addScooter(S);
    }
}
void Restaurant::pendingTOcooking()
{


    Orders* o = nullptr;
    Orders* temp=nullptr;  //for peeking and checking whether the orders arrival timestep is less than or equal current time step
    //COMBO orders highest priority
{
    Orders* temp = nullptr;
    while(Pend_COMBO.peek(temp) && temp->getRequestTime() <= currentTimestep) {
        ComboOrder* co = dynamic_cast<ComboOrder*>(temp);
        int needed = co->getNumChefsNeeded();

        // Must have at least 1 CS, and enough total chefs
        if(Free_CS.isEmpty()) break;
        if(Free_CS.getCount() + Free_CN.getCount() < needed) break;

        Orders* o; 
        Pend_COMBO.dequeue(o);
        co = dynamic_cast<ComboOrder*>(o);

        co->setAssignmentTime(currentTimestep);

        // Assign 1 CS (
        Chefs* c;
        Free_CS.dequeue(c);
        co->addChef(c);

        // Assign remaining chefs CN fall back to CS
        for(int i = 1; i < needed; i++) {
            if(!Free_CN.isEmpty()) { Free_CN.dequeue(c); }
            else                   { Free_CS.dequeue(c); }
            co->addChef(c);
        }

        // Cook time = ceil(size / total speed of all assigned chefs)
        int totalSpeed = 0;
        Chefs** chefs = co->getAssignedChefs();
        for(int i = 0; i < co->getNumChefsAssigned(); i++)
            totalSpeed += chefs[i]->getSpeed();

        int TR = currentTimestep + (int)ceil((float)co->getSize() / totalSpeed);
        co->setReadyTime(TR);
        cook_Ords.enqueue(o, TR);
    }
}
//now continue ODG, ODN, OT, OVG, OVC, OVN
    //restaurant flow: dine in->takeaway->delivery

    //starting with dine in orders
    //grilled
    while(Pend_ODG.peek(temp) && temp->getRequestTime()<=currentTimestep && !Free_CS.isEmpty()){
        //we first need to check if theres any pending odg orders then whether this order TQ smaller than
        //or equal to current timestep, and if theres any available special chefs
        Pend_ODG.dequeue(o);                  //safely dequeue
        assignchef(o);                        //assign chef accordingly
        o->setAssignmentTime(currentTimestep);               //set TA
        Chefs* c=o->getAssignedChef();
        int size=o->getSize();
        int TR = currentTimestep + (int)ceil((float)size/c->getSpeed());         //calculate TR
        o->setReadyTime(TR);
        cook_Ords.enqueue(o,TR);               //move to cooking orders queue
    }
    //normal
    while(Pend_ODN.peek(temp) && temp->getRequestTime()<=currentTimestep){
        //we first need to check if theres any pending odn orders then whether this order TQ smaller than
        //or equal to current timestep
        //we need to check if theres any available normal chefs, if not check for special chefs
        if((Free_CN.isEmpty() && !Free_CS.isEmpty()) || !Free_CN.isEmpty()){
        Pend_ODN.dequeue(o);                  //safely dequeue
        assignchef(o);                        //assign chef accordingly
        o->setAssignmentTime(currentTimestep);               //set TA
        Chefs* c=o->getAssignedChef();
        int size=o->getSize();
        int TR = currentTimestep +(int)ceil((float)size/c->getSpeed());         //calculate TR
        o->setReadyTime(TR);
        cook_Ords.enqueue(o,TR);               //move to cooking orders queue
        }
        else break;
    }
    
    //moving to takeaway orders whic only take normal chefs
    while(Pend_OT.peek(temp) && temp->getRequestTime()<=currentTimestep && !Free_CN.isEmpty()){
        //we first need to check if theres any pending ot orders then whether this order TQ smaller than
        //or equal to current timestep, and if theres any normal chefs available
        Pend_OT.dequeue(o);                  //safely dequeue
        assignchef(o);                        //assign chef accordingly
        o->setAssignmentTime(currentTimestep);               //set TA
        Chefs* c=o->getAssignedChef();
        int size=o->getSize();
        int TR = currentTimestep + (int)ceil((float)size/c->getSpeed());         //calculate TR
        o->setReadyTime(TR);
        cook_Ords.enqueue(o,TR);               //move to cooking orders queue
        
    }

    //and finally delivery orders
    //grilled
    int pri;
    while(Pend_OVG.peek(temp,pri) && temp->getRequestTime()<=currentTimestep && !Free_CS.isEmpty()){
        //we first need to check if theres any pending ovg orders then whether this order TQ smaller than
        //or equal to current timestep, and if theres any available special chefs
        Pend_OVG.dequeue(o,pri);                  //safely dequeue
        assignchef(o);                        //assign chef accordingly
        o->setAssignmentTime(currentTimestep);               //set TA
        Chefs* c=o->getAssignedChef();
        int size=o->getSize();
        int TR = currentTimestep + (int)ceil((float)size/c->getSpeed());         //calculate TR
        o->setReadyTime(TR);
        cook_Ords.enqueue(o,TR);               //move to cooking orders queue
    }
    //cold
    while(pend_OVC.peek(temp) && temp->getRequestTime()<=currentTimestep){
        //we first need to check if theres any pending ovc orders then whether this order TQ smaller than
        //or equal to current timestep
        //we need to check if theres any available normal chefs, if not check for special chefs
        if((Free_CN.isEmpty() && !Free_CS.isEmpty()) || !Free_CN.isEmpty()){
        pend_OVC.dequeue(o);                  //safely dequeue
        assignchef(o);                        //assign chef accordingly
        o->setAssignmentTime(currentTimestep);               //set TA
        Chefs* c=o->getAssignedChef();
        int size=o->getSize();
        int TR = currentTimestep + (int)ceil((float)size/c->getSpeed());         //calculate TR
        o->setReadyTime(TR);
        cook_Ords.enqueue(o,TR);               //move to cooking orders queue
        }
        else {break;}
    }
    //normal
    while(Pend_OVN.peek(temp) && temp->getRequestTime()<=currentTimestep && !Free_CN.isEmpty()){
        //we first need to check if theres any pending ovn orders then whether this order TQ smaller than
        //or equal to current timestep, and if theres any normal chefs available
        Pend_OVN.dequeue(o);                  //safely dequeue
        assignchef(o);                        //assign chef accordingly
        o->setAssignmentTime(currentTimestep);               //set TA
        Chefs* c=o->getAssignedChef();
        int size=o->getSize();
        int TR = currentTimestep + (int)ceil((float)size/c->getSpeed());         //calculate TR
        o->setReadyTime(TR);
        cook_Ords.enqueue(o,TR);               //move to cooking orders queue
    }
}


void Restaurant::cookingTOready()
{


    if(cook_Ords.isEmpty()) return;
    Orders* o=nullptr; Orders*temp=nullptr;
    int pri;
    while(cook_Ords.peek(temp,pri) && pri<=currentTimestep){
    cook_Ords.dequeue(o, pri);
    releaseChef(o); // release chef back to free list
    if(o->getType() == COMBO)  RDY_COMBO.enqueue(o);
    else if(o->getType() == OT)  RDY_OT.enqueue(o);
    else if (o->getType() == ODG || o->getType() == ODN)  RDY_OD.enqueue(o);
    else RDY_ov.enqueue(o); // OVC, OVG, OVN
    }
}

// 



void Restaurant::readyTOinservice()
{
    Orders* o = nullptr;
    Orders* temp = nullptr;

    // COMBO orders first
    while(!RDY_COMBO.isEmpty() && !Free_Scooters.isEmpty()) {
        Orders* peek = nullptr;
        RDY_COMBO.peek(peek);
        ComboOrder* co = dynamic_cast<ComboOrder*>(peek);
        if(!co) break;
        if(Free_Scooters.getCount() < co->getNumScootersNeeded()) break;
        if(peek->getReadyTime() > currentTimestep) break;

        RDY_COMBO.dequeue(o);
        co = dynamic_cast<ComboOrder*>(o);
        assignscooterCombo(co);

        int TS = currentTimestep;
        int maxTF = 0;
        Scooters** scooters = co->getAssignedScooters();
        for(int i = 0; i < co->getNumScootersAssigned(); i++) {
            int tf = TS + co->getdistance() / scooters[i]->getSpeed();
            if(tf > maxTF) maxTF = tf;
        }
        co->setServiceStart(TS);
        co->setFinishTime(maxTF);
        InServ_Orders.enqueue(o, -maxTF);
    }

    // OT orders
    while(RDY_OT.peek(temp) && temp->getReadyTime() <= currentTimestep) {
        RDY_OT.dequeue(o);
        FinalizeOT(o);
    }

    // OD orders
    LinkedQueue<Orders*> skipped;
    while(RDY_OD.peek(temp) && temp->getReadyTime() <= currentTimestep) {
        Tables* t = nullptr;
        if(temp->getCanshare()) {
            Busy_Sharable.peekBestFit(t, temp->getSeats());
            if(!t) Free_Tables.peekBestFit(t, temp->getSeats());
        } else {
            Free_Tables.peekBestFit(t, temp->getSeats());
        }

        if(!t) {
            // no table available, skip this order for now
            RDY_OD.dequeue(o);
            skipped.enqueue(o);
            break;
        }

        RDY_OD.dequeue(o);
assigntable(o);

if(!o->getAssignedTable()) {
    // table assignment failed, put back
    skipped.enqueue(o);
    break;
}

int TS = currentTimestep;
int TF = TS + o->getDuration();
o->setServiceStart(TS);
o->setFinishTime(TF);
InServ_Orders.enqueue(o, -TF);
    }

    // put skipped OD orders back at front
    while(!skipped.isEmpty()) {
        Orders* p;
        skipped.dequeue(p);
        // rebuild RDY_OD with skipped at front
        LinkedQueue<Orders*> rest;
        while(!RDY_OD.isEmpty()) {
            Orders* q;
            RDY_OD.dequeue(q);
            rest.enqueue(q);
        }
        RDY_OD.enqueue(p);
        while(!rest.isEmpty()) {
            Orders* q;
            rest.dequeue(q);
            RDY_OD.enqueue(q);
        }
    }

    // OV orders — move overwait OVG to separate list
    LinkedQueue<Orders*> normalOV;
    while(RDY_ov.dequeue(temp)) {
        if(temp->getType() == OVG && currentTimestep - temp->getReadyTime() > TH) {
            int pri = currentTimestep - temp->getRequestTime();
            Overwait_OVG.enqueue(temp, pri);
        } else {
            normalOV.enqueue(temp);
        }
    }
    while(normalOV.dequeue(temp)) {
        RDY_ov.enqueue(temp);
    }

    // Overwait OVG first (highest priority)
    int pri;
    while(!Free_Scooters.isEmpty() && Overwait_OVG.peek(temp, pri)) {
        if(temp->getReadyTime() > currentTimestep) break;
        Overwait_OVG.dequeue(o, pri);
        assignscooter(o);
        if(!o->getAssignedScooter()) {
            Overwait_OVG.enqueue(o, currentTimestep - o->getRequestTime());
            break;
        }
        int TS = currentTimestep;
        int TF = TS + o->getdistance() / o->getAssignedScooter()->getSpeed();
        o->setServiceStart(TS);
        o->setFinishTime(TF);
        InServ_Orders.enqueue(o, -TF);
    }

    // OVC first, then OVN/OVG
    LinkedQueue<Orders*> nonOVC;
    while(RDY_ov.peek(temp) && temp->getReadyTime() <= currentTimestep) {
        RDY_ov.dequeue(o);
        if(o->getType() == OVC) {
            if(Free_Scooters.isEmpty()) {
                nonOVC.enqueue(o); // treat as non-priority if no scooter
                break;
            }
            assignscooter(o);
            if(!o->getAssignedScooter()) {
                nonOVC.enqueue(o);
                break;
            }
            int TS = currentTimestep;
            int TF = TS + o->getdistance() / o->getAssignedScooter()->getSpeed();
            o->setServiceStart(TS);
            o->setFinishTime(TF);
            InServ_Orders.enqueue(o, -TF);
        } else {
            nonOVC.enqueue(o);
        }
    }

    // now assign scooters to OVN/OVG
    while(!Free_Scooters.isEmpty() && !nonOVC.isEmpty()) {
        nonOVC.dequeue(o);
        assignscooter(o);
        if(!o->getAssignedScooter()) {
            // put back and stop
            LinkedQueue<Orders*> reinsert;
            reinsert.enqueue(o);
            while(!nonOVC.isEmpty()) {
                Orders* q; nonOVC.dequeue(q); reinsert.enqueue(q);
            }
            while(!reinsert.isEmpty()) {
                Orders* q; reinsert.dequeue(q); RDY_ov.enqueue(q);
            }
            break;
        }
        int TS = currentTimestep;
        int TF = TS + o->getdistance() / o->getAssignedScooter()->getSpeed();
        o->setServiceStart(TS);
        o->setFinishTime(TF);
        InServ_Orders.enqueue(o, -TF);
    }

    // put remaining non-OVC back into RDY_ov
    while(!nonOVC.isEmpty()) {
        Orders* q; nonOVC.dequeue(q); RDY_ov.enqueue(q);
    }
}



void Restaurant::inserviceTofinished(){
    Orders* temp=nullptr; int pri;
    LinkedQueue<Orders*> notDone;
    
    while(InServ_Orders.peek(temp, pri)){
        InServ_Orders.dequeue(temp, pri);
        
        if(temp->getType()==ODG || temp->getType()==ODN){
            if(!Check_finished_OD(temp))
                notDone.enqueue(temp);
        }
        else if(temp->getType()==OVC || temp->getType()==OVN || temp->getType()==OVG){
            if(!Check_finished_OV(temp))
                notDone.enqueue(temp);
        }
        else if(temp->getType()==OT){
            if(temp->getFinishTime() <= currentTimestep)
                Finished_orders.push(temp);
            else
                notDone.enqueue(temp);
        }
        else if(temp->getType()==COMBO){
            if(temp->getFinishTime() <= currentTimestep)
                Finished_orders.push(temp);
            else
                notDone.enqueue(temp);
        }
        else notDone.enqueue(temp);
    }
    
    while(!notDone.isEmpty()){
        Orders* o;
        notDone.dequeue(o);
        InServ_Orders.enqueue(o, -o->getFinishTime());
    }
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

void Restaurant::LoadOutputFile(){
    ofstream outFile("output.txt");
    outFile << "Restaurant Output\n";

    int numOfOrders = Finished_orders.getCount();
    int numCancelled = Cancelled_orders.getCount();
    int No_OD=0, No_OT=0, No_OV=0, No_COMBO = 0; ; 
    int ti=0, tc=0, tw=0, tserv=0;
    int count=0;
    int SC_utili=0, CH_utili=0;
    int totalChefs = Free_CS.getCount() + Free_CN.getCount();

    for(int i=0; i<numOfOrders; i++){
        Orders* ptr;
        Finished_orders.pop(ptr);
        ti += ptr->getTI();
        tc += ptr->getTC();
        tw += ptr->getTW();
        tserv += ptr->getTserv();
        if(i == numOfOrders-1) TotalSimulationTime = ptr->getFinishTime();
        if(ptr->getTW() > TH) count++;
        if(ptr->getType()==ODG || ptr->getType()==ODN){
            No_OD++; 
            CH_utili += ptr->getTC();
        }
        else if(ptr->getType()==OVC || ptr->getType()==OVN || ptr->getType()==OVG){
            No_OV++; 
            SC_utili += ptr->getTserv();
        }
        else if(ptr->getType()==OT){
            No_OT++;
        }
        else if(ptr->getType()==OT || ptr->getType()==OVN || ptr->getType()==OVC) { CH_utili += ptr->getTC(); }
        else if(ptr->getType()==COMBO){
            No_COMBO++;
            ComboOrder* co = dynamic_cast<ComboOrder*>(ptr);
            if(co){
                SC_utili += ptr->getTserv() * co->getNumScootersUsed();
                CH_utili += ptr->getTC()    * co->getNumChefsUsed();
            }
        }

        ptr->printToFile(outFile);
        Finished_orders.push(ptr);
    }

    outFile << "total number of orders is: " << numOfOrders + numCancelled << endl;
    outFile << "number of OD orders is: " << No_OD << endl;
    outFile << "number of OT orders is: " << No_OT << endl;
    outFile << "number of OV orders is: " << No_OV << endl;
    outFile << "number of COMBO orders is: " << No_COMBO << endl;
    outFile << "total number of chefs is: " << totalChefs << endl;
    outFile << "The number of Special chefs is: " << Free_CS.getCount() << endl;
    outFile << "The number of normal chefs is: " << Free_CN.getCount() << endl;
    outFile << "total number of scooters is: " << NO_Scooters << endl;
    outFile << "The number of free scooters is: " << Free_Scooters.getCount() << endl;
    outFile << "The number of back scooters is: " << Back_Scooters.getCount() << endl;
    outFile << "The number of maint scooters is: " << Maint_Scooters.getCount() << endl;
    outFile << "The number of rescue scooters is: " << Rescue_Scooters.getCount() << endl;

    int total = numOfOrders + numCancelled;
    if(total > 0){
        outFile << "percentage of finished orders: " << (double)numOfOrders/total*100 << endl;
        outFile << "percentage of Cancelled orders: " << (double)numCancelled/total*100 << endl;
    }

    if(numOfOrders > 0){
        outFile << "percentage of overwait orders: " << (double)count/numOfOrders*100 << endl;
        outFile << "average of TI: " << (double)ti/numOfOrders << endl;
        outFile << "average of TW: " << (double)tw/numOfOrders << endl;
        outFile << "average of Tserv: " << (double)tserv/numOfOrders << endl;
        outFile << "average of TC: " << (double)tc/numOfOrders << endl;
    }

    if(TotalSimulationTime > 0 && NO_Scooters > 0)
        outFile << "scooters utilization: " << (double)SC_utili/(TotalSimulationTime*NO_Scooters)*100 << endl;
    if(TotalSimulationTime > 0 && totalChefs > 0)
        outFile << "chef utilization: " << (double)CH_utili/(TotalSimulationTime*totalChefs) *100<< endl;
}


void Restaurant::ScooterFailures()
{
    LinkedQueue<Orders*> temp;
    Orders* O;
    int pri;

    while (InServ_Orders.peek(O, pri))
    {
        InServ_Orders.dequeue(O, pri);
        Scooters* S = O->getAssignedScooter();
        if (S&&(O->getType() == OVC || O->getType() == OVG || O->getType() == OVN) &&S->getItWillFail() &&
            S->getfailtime() <= currentTimestep)
        {
            Scooters* failedS = O->getAssignedScooter();
            int failDist = S->getfaildistance();
            int remaining = O->getdistance() - failDist;

            if (!Free_Scooters.isEmpty())
            {
                Scooters* rescueS = nullptr;
                int p;
                Free_Scooters.dequeue(rescueS, p);

                int returnTime = currentTimestep + (failDist / failedS->getSpeed()) * 2;
                Back_Scooters.enqueue(failedS, -returnTime);

                int timeToFinish = currentTimestep + failDist / rescueS->getSpeed() + remaining / rescueS->getSpeed();

                O->setAssignedScooter(rescueS);
                O->setFinishTime(timeToFinish);

                rescueS->setIsRescue(true); // ADD THIS
                Rescue_Scooters.enqueue(rescueS);
                temp.enqueue(O);
            }
            else
            {
                temp.enqueue(O);
            }

        }
        else {
            temp.enqueue(O);
        }
    }

    while (!temp.isEmpty()) {
        temp.dequeue(O);
        InServ_Orders.enqueue(O,- O->getFinishTime());
    }
}



void Restaurant::checkScooterLists() 
{
    Scooters* S;
    int readyT;
    while (Back_Scooters.peek(S, readyT))
    {
        if (-readyT <= currentTimestep)
        {
            Back_Scooters.dequeue(S, readyT);
            if(S->getIsRescue()){
                Rescue_Scooters.dequeue(S); 
                S->setIsRescue(false);
            }
            if (S->Need_Maint()){
                S->setMaintEndTime(currentTimestep + S->getMaint_Dur());
                Maint_Scooters.enqueue(S);
            }
            else
                Free_Scooters.enqueue(S, -S->Totaldistance());
        }
        else break;
    }

    
    int maintCount = Maint_Scooters.getCount();
    for(int i = 0; i < maintCount; i++)
    {
        Maint_Scooters.dequeue(S);
        if (S->getMaintEndTime() <= currentTimestep)
        {
            S->AfterMaint();
            Free_Scooters.enqueue(S, -S->Totaldistance());
        }
        else
        {
            Maint_Scooters.enqueue(S); // put back
        }
    }
}





bool Restaurant::Check_finished_OV(Orders*o){
     if(o->getFinishTime()<=currentTimestep){
    releaseScooter(o);
   // o->setFinishTime(currentTimestep);
    Finished_orders.push(o);
    return true;
    }
    return false;
}
bool Restaurant::Check_finished_OD(Orders*o){
    if(o->getFinishTime()<=currentTimestep){
    releaseTable(o);
   // o->setFinishTime(currentTimestep);
    Finished_orders.push(o);
    return true;
    }
    return false;
}
void Restaurant::FinalizeOT(Orders*o){
    o->setServiceStart(currentTimestep);
    int TF=currentTimestep+1;
    o->setFinishTime(TF);
    InServ_Orders.enqueue(o, -TF);
}

void Restaurant::addPendingOrder(Orders* o)
{
    if(o->getType()==OVC) pend_OVC.enqueue(o);
    if(o->getType()==OVG) {
        int pri=o->getprice()*6+o->getdistance()*3+o->getSize()*1;
        Pend_OVG.enqueue(o,pri);
    }
    if(o->getType()==OVN) Pend_OVN.enqueue(o);
    if(o->getType()==ODG) Pend_ODG.enqueue(o);
    if(o->getType()==ODN) Pend_ODN.enqueue(o);
    if(o->getType()==OT) Pend_OT.enqueue(o);
    if(o->getType()==COMBO) Pend_COMBO.enqueue(o);

}
void Restaurant::cancelOrderByID(int id)
{

    Orders* o = nullptr;
    if(pend_OVC.CancelOrder(id, o)){
        Cancelled_orders.enqueue(o); return; 
    }
    if(cook_Ords.CancelOrder(id, o)){
        releaseChef(o);
        Cancelled_orders.enqueue(o); return;
    }
    if(RDY_ov.CancelOrder(id, o)){
        Cancelled_orders.enqueue(o); return;
    }
}
void Restaurant::LoadInputFile(){
ifstream inFile("input1.txt");  

    if (!inFile) {
        cout << "Error: file not found!" << endl;
        return;
    }

    cout << "File opened successfully " << endl;
    int NO_CN ,NO_CS , CN_speed ,CS_speed;
    inFile>>NO_CN>>NO_CS;
    inFile>>CN_speed>>CS_speed;
    int i=1;
    for(;i<=NO_CN;i++){
        Chefs *ch=new Chefs(i,CN,CN_speed);
        Free_CN.enqueue(ch);
    }
    for(int k=1;k<=NO_CS;k++){
        i++;
        Chefs *ch=new Chefs(i,CS,CS_speed);
        Free_CS.enqueue(ch);
    }
    int  Scooter_Speed ,MAIN_ORDS , MAIN_DUR;
    inFile>>NO_Scooters>>Scooter_Speed;
    inFile>>MAIN_ORDS>>MAIN_DUR;
    for(int j=1;j<=NO_Scooters;j++){
        Scooters * sc=new Scooters (j,Scooter_Speed,MAIN_ORDS,MAIN_DUR);
        Free_Scooters.enqueue(sc , j);
    }
    int Total_NO_Tables , Table_Count , Capacity;
    inFile>>Total_NO_Tables;
    i=1;
    while(Total_NO_Tables){
        inFile>>Table_Count>>Capacity;
        for(int j=1;j<=Table_Count;j++){
            Tables * T=new Tables (i,Capacity);
            Free_Tables.enqueue(T,i);
            i++;
        }
        Total_NO_Tables=Total_NO_Tables-Table_Count;
    }
    int t;
    inFile>>t;
    TH=t;
    int M;
    inFile>>M;
    i=1;
    for(;i<=M;i++){
        char typeAction;
        inFile>>typeAction;
        if(typeAction=='Q'){
            int tq , id ,s ,p ,noSEATS=0 ,orderDUR=0  ;
            string type;
            OrderType t;
            int DIS=0;
            char CAN_s='N';
            bool canSHARE=false;
            inFile>>type>>tq>>id>>s>>p;
            if(type=="ODG"){t=ODG;
            inFile>>noSEATS>>orderDUR>>CAN_s;
            if(CAN_s=='Y'||CAN_s=='y'){canSHARE=1;}
            else{canSHARE=0;}
            }
            else if(type=="ODN"){t=ODN;
            inFile>>noSEATS>>orderDUR>>CAN_s;
            if(CAN_s=='Y'||CAN_s=='y'){canSHARE=1;}
            else{canSHARE=0;}
            }
            else if(type=="OT"){t=OT;}
            else if(type=="OVC"){t=OVC;
            inFile>>DIS;
            }
            else if(type=="OVN"){t=OVN;
            inFile>>DIS;
            }
            else if(type=="OVG"){t=OVG;
            inFile>>DIS;
            }
            else {
            cout << "Invalid order type!" << endl;
            continue;
            }
            
            RequestAction * ac =new RequestAction(tq,id,t,s,p,noSEATS,orderDUR,canSHARE,DIS);
            Actions_List.enqueue(ac);
            continue;
        }
        else if(typeAction=='X'){
            int tq , id  ;
            
            inFile>>tq>>id;
            
            CancelAction * ac =new CancelAction(tq,id);
            Actions_List.enqueue(ac);
            continue;
        }
       else if(typeAction == 'C') {
                string type;        // reads "COMBO"
                int tq, id, s, p;
                int DIS, nChefs, nScooters;
                
                inFile >> type >> tq >> id >> s >> p >> DIS >> nChefs >> nScooters;
                 
                RequestAction* ac = new RequestAction(tq, id, COMBO, s, p, 0, 0, false, DIS, nChefs, nScooters);
                Actions_List.enqueue(ac);
                continue;
            }
        
    }

}
//OrderType T =R->getOrderType();
// if (Actions_List.isEmpty()) return;
void Restaurant::MovFromActionList(){
   
    while (!Actions_List.isEmpty()){
        Action* A;
        Actions_List.peek(A);
        int t=A->getActionTime();
        if (t== currentTimestep){
        RequestAction* R = dynamic_cast<RequestAction*>(A);
        if(R){
            Actions_List.dequeue(A);
            R->Act(this);
        }
        else{
            CancelAction * CA=dynamic_cast<CancelAction*>(A);
            Actions_List.dequeue(A);
            CA->Act(this);
        }
}
else{break;}
}
return;
}
void Restaurant::PrintCurrentStatus()
{
    cout << "Current Timestep:" << currentTimestep << endl;
    
    ui.printActions(Actions_List);
    ui.printPending(pend_OVC, Pend_OT, Pend_OVN, Pend_OVG, Pend_ODG, Pend_ODN, Pend_COMBO);
    ui.printAvalibale_ChefsID(Free_CS, Free_CN); 
    ui.printCookOrds(cook_Ords);
    ui.printReady(RDY_ov, RDY_OD, RDY_OT, RDY_COMBO);
    ui.printFree_Scooters(Free_Scooters); 
    ui.printFreeTables(Free_Tables);      
    ui.printInserviseOrds(InServ_Orders);
    ui.printMaint_Scooters(Maint_Scooters); 
    ui.printBack_Scooters(Back_Scooters);   
    ui.printCancelled_orders(Cancelled_orders);
    ui.printFinished_orders(Finished_orders);

    ui.waitForKey(); 
}
void Restaurant::runSim()
{
   
    int currentMode = ui.getMode(); 

    LoadInputFile();

  
    if (currentMode == 2) {
        ui.printSilentStart();    }
    while (!Actions_List.isEmpty()   || !Pend_OVG.isEmpty()  ||
       !pend_OVC.isEmpty()        || !Pend_OVN.isEmpty()  ||
       !Pend_ODG.isEmpty()        || !Pend_ODN.isEmpty()  || !Pend_OT.isEmpty()  ||
       !RDY_OD.isEmpty()          || !RDY_OT.isEmpty()    || !RDY_ov.isEmpty()   ||
       !cook_Ords.isEmpty()       || !InServ_Orders.isEmpty() || !Pend_COMBO.isEmpty() ||
       !Back_Scooters.isEmpty()   || !Maint_Scooters.isEmpty() || !RDY_COMBO.isEmpty() ||
       !Overwait_OVG.isEmpty())
    {
        currentTimestep++;


        MovFromActionList();      
        checkScooterLists();      
        inserviceTofinished();    
        pendingTOcooking();       
        cookingTOready();         
        readyTOinservice();       
        ScooterFailures();        

       
        if (currentMode == 1) 
        {
            PrintCurrentStatus(); 
        }
        
    }

   
    LoadOutputFile(); 

   
    if (currentMode == 2) {
        ui.printSilentEnd();
    }
}