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
#include "UI.h"
#include <iostream>
using namespace std;

class Restaurant{
    Fit_Tables Free_Tables;
    Fit_Tables Busy_Sharable;
    Fit_Tables Busy_NoShare;
    priQueue<Orders*> Pend_OVG;
    priQueue<Orders*> InServ_Orders;
    Cook_Ords cook_Ords;
    Pend_OVC pend_OVC;


    UI ui; 
public:





void runRandomSim();
};