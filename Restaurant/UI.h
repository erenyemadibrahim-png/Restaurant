#pragma once
#include "derived_ds/priQueue.h"
#include "Chefs.h"
#include "Orders.h"
#include "Scooters.h"
#include "Tables.h"
#include "Defs.h"
#include "derived_ds/Cook_Ords.h"
#include "derived_ds/Pend_OVC.h"
#include "derived_ds/RDY_OV.h"
#include "derived_ds/Fit_Tables.h"
#include "derived_ds/ArrayStack.h"
#include "Action.h"
#include <iostream>
using namespace std;


class UI{
int mode;
public:
    int getMode();
    void waitForKey();
    void printPending(Pend_OVC& p, LinkedQueue<Orders*>& p_OT, LinkedQueue<Orders*>& p_OVN , priQueue<Orders*>& P_OVG,LinkedQueue<Orders*>&P_ODG,LinkedQueue<Orders*>&P_ODN,LinkedQueue<Orders*>& P_COMBO);
    void printCookOrds(Cook_Ords& c);
    void printReady(RDY_OV &R_OV ,LinkedQueue<Orders*>&R_OD ,LinkedQueue<Orders*>&R_OT,LinkedQueue<Orders*>& R_COMBO);
    void printFree_Scooters(priQueue<Scooters*>& F);
    void printFreeTables(Fit_Tables& t);
    void printInserviseOrds(priQueue<Orders*> &InServ_Ords);
    void printMaint_Scooters(LinkedQueue<Scooters*>& M);
    void printBack_Scooters(priQueue<Scooters*>& B);
    void printCancelled_orders(LinkedQueue<Orders*>& CO);
    void printFinished_orders(LinkedQueue<Orders*>& FO);
    void printActions(LinkedQueue<Action*>& actions);
    void printAvalibale_ChefsID (LinkedQueue<Chefs*>& CS , LinkedQueue<Chefs*>& CN);
    void printSilentStart();
    void printSilentEnd();

    
};
