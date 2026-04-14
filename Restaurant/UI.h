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
#include <iostream>
using namespace std;


class UI{
int mode;
public:
    int getMode();
    void waitForKey();
    
    
    void printPend_OVC(Pend_OVC& p);
    void printCookOrds(Cook_Ords& c);
    void printFreeTables(Fit_Tables& t);
    void printBusySharable(Fit_Tables& t);
    void printBusyNoShare(Fit_Tables& t);
};

