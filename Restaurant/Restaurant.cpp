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

void Restaurant::assignscooter()
{
    Orders* O = nullptr;
    Scooters* S = nullptr;
    int pri;
   
    while (!Free_Scooters.isEmpty() && !RDY_ov.isEmpty())
    {
       
        Free_Scooters.dequeue(S, pri);
        RDY_ov.dequeue(O);

        O->setAssignedScooter(S);

        int TS = currentTimestep;
        int TF = TS + O->getdistance() / S->getSpeed();

        O->setServiceStart(TS);
        O->setFinishTime(TF);

        InServ_Orders.enqueue(O, TF);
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
    Orders* temp=nullptr;  //for peeking and checking whether the orders arrival timestep is less than or equal current time step
    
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
    if(o->getType() == OT)  RDY_OT.enqueue(o);
    else if (o->getType() == ODG || o->getType() == ODN)  RDY_OD.enqueue(o);
    else RDY_ov.enqueue(o); // OVC, OVG, OVN
    }
}

void Restaurant::readyTOinservice()
{
    Orders* o=nullptr; Orders*temp=nullptr;
    // OT customer picks up the order up after one time step so we set TS as current timestep
    while(RDY_OT.peek(temp) && temp->getReadyTime()<=currentTimestep){
        RDY_OT.dequeue(o);
        o->setServiceStart(currentTimestep);
        int TF=currentTimestep+1;
        o->setFinishTime(TF);
        InServ_Orders.enqueue(o, TF);
    }

    

    // OD assign table
    while(RDY_OD.peek(temp) && temp->getReadyTime()<=currentTimestep){
        Tables*t=nullptr;
        if(temp->getCanshare()){
            Busy_Sharable.peekBestFit(t,temp->getSeats());
            if(!t) Free_Tables.peekBestFit(t,temp->getSeats());
        }
        else Free_Tables.peekBestFit(t,temp->getSeats());

        if(!t) break;

        RDY_OD.dequeue(o);
        assigntable(o);

        int TS = currentTimestep;
        int TF = currentTimestep + o->getDuration();
        o->setFinishTime(TF);
        o->setServiceStart(TS);
        InServ_Orders.enqueue(o, TF);
    }


    // OV assign scooter
   
    
}

void Restaurant::inserviceTofinished()
{
    Orders* o=nullptr; Orders* temp=nullptr; int pri;
    while(InServ_Orders.peek(temp,pri) && temp->getTF()<=currentTimestep){
        InServ_Orders.dequeue(o, pri);
        if(o->getType() == OVC || o->getType() == OVG || o->getType() == OVN){
            releaseScooter(o);
        }
        else if(o->getType() == ODG || o->getType() == ODN){
            releaseTable(o);
        }
        Finished_orders.enqueue(o);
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


void Restaurant::checkScooterLists() 
{
    Scooters* S;
    int readyT;
    while (Back_Scooters.peek(S, readyT))
    {
        if (readyT <= currentTimestep)
        {
            Back_Scooters.dequeue(S, readyT);
            if (S->Need_Maint())
            {
                S->setMaintEndTime( currentTimestep + S->getMaint_Dur());
                Maint_Scooters.enqueue(S);
            }
            else
                Free_Scooters.enqueue(S, -S->Totaldistance());
        }
        else
            break;
    }
 
    while (Maint_Scooters.peek(S))
    {
        if (S->getMaintEndTime() <= currentTimestep)
        {
            Maint_Scooters.dequeue(S);
            S->AfterMaint(); // reset maintenance counter
            Free_Scooters.enqueue(S, -S->Totaldistance()); // negative because priqueue is descending not ascending
        }
        else
            break;
    }
}

void Restaurant::Check_finished_OV()
{
    Orders* O;
    Scooters* S;
    int pri;
    while (InServ_Orders.peek(O,pri))
    {
        if (O->getFinishTime() == currentTimestep)
        {
            InServ_Orders.dequeue(O, pri);
            Finished_orders.enqueue(O);
            S = O->getAssignedScooter();

            int arrivetime = currentTimestep + O->getdistance() / S->getSpeed();
            Back_Scooters.enqueue(S,arrivetime);
        }
        else
            break;
    }

}
void Restaurant::Check_finished_OD(){
    while (!InServ_Orders.isEmpty()){
         Orders* Ord;
         int pri;
         InServ_Orders.peek(Ord,pri);
         OrderType t=Ord->getType();
         if(t==ODG || t==ODN ){
            int FT=Ord->getFinishTime();
            if(FT<= currentTimestep){
                if(Ord->getCanshare()){
                    int NO_SEATS=Ord->getSeats();
                    Tables* table=Ord->getAssignedTable();
                    NO_SEATS=NO_SEATS+table->getfreeseats();
                    table->setfreeseats(NO_SEATS);
                    if(NO_SEATS==table->getcapacity()){
                        Busy_Sharable.dequeue(table,NO_SEATS);
                        Free_Tables.enqueue(table,NO_SEATS);
                    }
                    InServ_Orders.dequeue(Ord,pri);
                    Finished_orders.enqueue(Ord);
                }
                else{
                    Tables* table=Ord->getAssignedTable();
                    table->setfreeseats(table->getcapacity());
                    Busy_NoShare.dequeue(table,pri);
                    Free_Tables.enqueue(table,table->getcapacity());
                    InServ_Orders.dequeue(Ord, pri);
                    Finished_orders.enqueue(Ord);
                }
            }
            else{break;}
         }
         else{break;}
    }
}
void Restaurant::addPendingOrder(Orders* o)
{
    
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
ifstream inFile("input.txt");  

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
    int NO_Scooters ,Scooter_Speed ,MAIN_ORDS , MAIN_DUR;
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
        if(typeAction=='X'){
            int tq , id  ;
            
            inFile>>tq>>id;
            
            CancelAction * ac =new CancelAction(tq,id);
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
void Restaurant::runSim()
{



}
