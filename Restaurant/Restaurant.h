#pragma once
#include "derived_ds/priQueue.h"
#include "Chefs.h"
#include "Orders.h"
#include "ComboOrders.h"
#include "Scooters.h"
#include "Tables.h"
#include "Defs.h"
#include "derived_ds/Cook_Ords.h"
#include "derived_ds/Pend_OVC.h"
#include "derived_ds/Fit_Tables.h"
#include "derived_ds/RDY_OV.h"
#include "UI.h"
#include "derived_ds/ArrayStack.h"
#include "Action.h"
#include <iostream>
using namespace std;

class Restaurant{
    Fit_Tables Free_Tables;
    Fit_Tables Busy_Sharable;
    Fit_Tables Busy_NoShare;

    priQueue<Orders*> Pend_OVG;
    Pend_OVC pend_OVC;
    LinkedQueue<Orders*>Pend_OVN;
    LinkedQueue<Orders*>Pend_ODG;
    LinkedQueue<Orders*>Pend_ODN;
    LinkedQueue<Orders*>Pend_OT;
    LinkedQueue<Orders*>Pend_COMBO;



    LinkedQueue<Orders*> RDY_OD;
    LinkedQueue<Orders*> RDY_OT;
    RDY_OV RDY_ov;
    LinkedQueue<Orders*> RDY_COMBO;

    priQueue<Orders*> InServ_Orders;
    LinkedQueue<Orders*> Cancelled_orders;
    ArrayStack<Orders*> Finished_orders;
    Cook_Ords cook_Ords;

    priQueue<Orders*> Overwait_OVG;

    priQueue<Scooters*> Free_Scooters;
    priQueue<Scooters*> Back_Scooters;
    LinkedQueue<Scooters*> Maint_Scooters;
    LinkedQueue<Scooters*> Rescue_Scooters;

    LinkedQueue<Chefs*>Free_CS;
    LinkedQueue<Chefs*>Free_CN;

    LinkedQueue<Action*> Actions_List;
    UI ui; 

    int currentTimestep , TH ,TotalSimulationTime ,NO_Scooters;
public:

//chef management
void releaseChef(Orders* chef);
void assignchef(Orders*o);
//scooter management
void releaseScooter(Orders* s);
void assignscooter(Orders* o);
void assignscooterCombo(ComboOrder* co); //combo 
//table management
void releaseTable(Orders*t);
void assigntable(Orders*o);


//order transitions
void pendingTOcooking();
void cookingTOready();
void readyTOinservice();
void inserviceTofinished();

// Cancel transitions
void pendingTOcancelled(int id);                   
void cookingTOcancelled(int id); 
void readyTOcancelled(int id);

//scooters transitions
void checkScooterLists();

void ScooterFailures();

//utility functions
void FinalizeOT(Orders* o);
bool Check_finished_OV(Orders* o);  
bool Check_finished_OD(Orders* o);

//order add and request
void addPendingOrder(Orders* o);
void cancelOrderByID(int id);

void LoadInputFile();
void MovFromActionList();
void LoadOutputFile();

void BackToMaintenance();

void PrintCurrentStatus();


void runSim();
};
