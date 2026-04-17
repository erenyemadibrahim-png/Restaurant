// Restaurant.cpp
#include "Restaurant.h"
#include <cstdlib>
#include <ctime>
using namespace std;

void Restaurant::assignchef(Orders*o){
    if(!Free_CS.isEmpty()){
        Chefs* c; Free_CS.dequeue(c);
        if(o->getType()==0 ||o->getType()==5) o->setAssignedChef(c); 
        return;
    }   /////checks whether theres free s chefs and if not this means if the order is ovg or odg it skips this time step
    if(o->getType()==0 ||o->getType()==5){return;}

    //here we make sure that only normal orders reach this condition
    if(!Free_CN.isEmpty()){
        Chefs* c; Free_CN.dequeue(c);
        o->setAssignedChef(c); return;
    }
    if(o->getType()==2){return;}//for ot it can only be assigned to normal chef so return
    if(!Free_CS.isEmpty()){
        Chefs* c; Free_CS.dequeue(c);
        o->setAssignedChef(c);   //for normal orders if cn is empty
        return;
    }
    return;

}

void Restaurant::releaseChef(Orders*o){
    Chefs*c=o->getAssignedChef();
    o->setAssignedChef(nullptr);
    if(c->getType()==0) Free_CS.enqueue(c);     //checks for type of chef
    Free_CN.enqueue(c);
}

void Restaurant::releaseTable(Orders*o){
    Tables*t=o->getAssignedTable();     
    o->setAssignedTable(nullptr);
    int seats= o->getSeats();
    t->setfreeseats(seats+t->getfreeseats());
    if(t->getcapacity()==t->getfreeseats()){
        if(o->getCanshare())
        Free_Tables.enqueue(t,-t->getfreeseats());  //negative beacause priqueue is descending not ascending
    }
    else{
    
    }
    
}
