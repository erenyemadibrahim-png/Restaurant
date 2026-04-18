#pragma once
#include "derived_ds/priQueue.h"
#include "Chefs.h"
#include "Orders.h"
#include "Scooters.h"
#include "Tables.h"
#include "Defs.h"
#include "derived_ds/Cook_Ords.h"
#include "derived_ds/Pend_OVC.h"
#include "derived_ds/Fit_Tables.h"
#include "derived_ds/RDY_OV.h"
#include "UI.h"
#include "Action.h"
#include <iostream>
using namespace std;

class Restaurant{
    Fit_Tables Free_Tables;
    Fit_Tables Busy_Sharable;
    Fit_Tables Busy_NoShare;
    priQueue<Orders*> Pend_OVG;
    LinkedQueue<Orders*>Pend_OT;
    LinkedQueue<Orders*>Pend_OVN;
    priQueue<Orders*> InServ_Orders;
    LinkedQueue<Orders*> Cancelled_orders;
    LinkedQueue<Orders*> Finished_orders;
    Cook_Ords cook_Ords;
    Pend_OVC pend_OVC;
    priQueue<Scooters*> Free_Scooters;
    priQueue<Scooters*> Back_Scooters;
    LinkedQueue<Scooters*> Maint_Scooters;
    LinkedQueue<Orders*>Pend_ODG;
    LinkedQueue<Orders*>Pend_ODN;
    LinkedQueue<Chefs*>Free_CS;
    LinkedQueue<Chefs*>Free_CN;
    LinkedQueue<Orders*>RDY_OD;
    LinkedQueue<Orders*>RDY_OT;
    RDY_OV RDY_OV;


    UI ui; 
public:

//chef management
void releaseChef(Chefs* chef);
void assignchef(Orders*o);
//scooter management
void releaseScooter(Scooters* s);
void assignscooter(Orders*o);
//table management
void releaseTable(Tables*t);
void assigntable(Orders*o);


//order transitions
void pendingTOcooking(Orders* o, Chefs*c);
void cookingTOready(Orders*o);
void readyTOinservice(Orders*o, Scooters*s);
void readyTOinservice(Orders*o, Tables*t);   //overloaded
void inserviceTofinished(Orders*o);

// Cancel transitions
void pendingTOcancelled(Orders* o);                   
void cookingTOcancelled(Orders* o, Chefs* chefToRelease); 





void runRandomSim();
};