#include "UI.h"
#include <iostream>
using namespace std;

int UI::getMode() {
    cout << "Select mode: 1- Interactive  2- Silent" << endl;
    cin >> mode;
    cin.ignore();
    return mode;
}

void UI::waitForKey() {
    cout << "PRESS ANY KEY TO MOVE TO NEXT STEP !" << endl;
    cin.get();
}

void UI::printPend_OVC(Pend_OVC& p) {
    cout << "------------- Pending Orders IDs ---------------------" << endl;
    p.Print();
}

void UI::printCookOrds(Cook_Ords& c) {
    cout << "------------- Cooking orders [Orders ID, chef ID] ---------------------" << endl;
    c.Print();
}

void UI::printFreeTables(Fit_Tables& t) {
    cout << "------------- Available tables [ID, capacity, free seats] ----------------------" << endl;
    t.Print();
}

void UI::printBusySharable(Fit_Tables& t) {
    cout << "------------- Busy Sharable tables [ID, capacity, free seats] ----------------------" << endl;
    t.Print();
}

void UI::printBusyNoShare(Fit_Tables& t) {
    cout << "------------- Busy No-Share tables [ID, capacity, free seats] ----------------------" << endl;
    t.Print();
}

// void UI::printFree_Scooters(& S) {
//     cout << "-------------Available scooters IDs----------------------" << endl;
//     S.Print();
// }

// void UI::printMaint_Scooters(& S) {
//     cout << "-------------In-maintainance scooters IDs----------------------" << endl;
//     S.Print();
// }

// void UI::printBack_Scooters(& S) {
//     cout << "-------------Scooters Back to Restaurant IDs----------------------" << endl;
//     S.Print();
// }