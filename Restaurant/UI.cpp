#include "UI.h"
#include <iostream>
using namespace std;

int UI::getMode() {
    cout << "Select mode: 1- Interactive  2- Silent" << endl;
    cin >> mode;
    cin.ignore();
    return mode;
}
void UI::printSilentStart() {
    cout << "Simulation Starts in Silent mode ..." << endl;
}

void UI::printSilentEnd() {
    cout << "Simulation ends, Output file created" << endl;
}

void UI::waitForKey() {
    cout << "PRESS ANY KEY TO MOVE TO NEXT STEP !" << endl;
    cin.get();
}
void UI::printActions(LinkedQueue<Action*>& actions) {
    cout << "=============== Actions List ================" << endl;
    actions.Print();
}
void UI::printPending(Pend_OVC& p, LinkedQueue<Orders*>& p_OT,LinkedQueue<Orders*>& p_OVN , priQueue<Orders*>& P_OVG,LinkedQueue<Orders*>&P_ODG,LinkedQueue<Orders*>&P_ODN, LinkedQueue<Orders*>& P_COMBO) {
    cout << "------------- Pending Orders IDs ---------------------" << endl;
     cout << P_COMBO.getCount() << " COMBO: "; P_COMBO.Print(); cout << endl;
    cout << p.getCount() << " OVC: "; 
    p.Print_OVC(); cout << endl;
    cout << p_OT.getCount() << " OT: "; 
    p_OT.Print(); cout << endl;
    cout << p_OVN.getCount() << " OVN: "; 
    p_OVN.Print(); cout << endl;
    cout << P_OVG.getCount() << " OVG: "; 
    P_OVG.Print(); cout << endl;
    cout << P_ODG.getCount() << " ODG: "; 
    P_ODG.Print(); cout << endl; 
    cout << P_ODN.getCount() << " ODN: "; 
    P_ODN.Print(); cout << endl; 
    
}

void UI::printCookOrds(Cook_Ords& c) {
    cout << "------------- Cooking orders [Orders ID, chef ID] ---------------------" << endl;
    c.Print();
    cout<<endl;
}

void UI::printReady(RDY_OV &R_OV, LinkedQueue<Orders *> &R_OD, LinkedQueue<Orders *> &R_OT,LinkedQueue<Orders*>& R_COMBO)
{
    cout << "------------- Ready Orders IDs ---------------------" << endl;
      cout << R_COMBO.getCount() << " Ready COMBO: "; R_COMBO.Print(); cout << endl;
    cout << R_OV.getCount() << " Ready OV: "; R_OV.Print() ;
    cout << R_OD.getCount() << " Ready OD: "; R_OD.Print(); cout << endl;
    cout << R_OT.getCount() << " Ready OT: "; R_OT.Print(); cout << endl; // ← was "Ready OD"
}

void UI::printFreeTables(Fit_Tables& t) {
    cout << "------------- Available tables [ID, capacity, free seats] ----------------------" << endl;
    t.Print();
    cout<<endl;
}

void UI::printInserviseOrds(priQueue<Orders *> &InServ_Ords)
{
    cout<<"-------------In-Service orders [order ID, scooter/Table ID]--------------"<<endl;
    cout<<InServ_Ords.getCount()<<" Orders: ";
    InServ_Ords.Print();
    cout<<endl;
}


void UI::printFree_Scooters(priQueue<Scooters*>&F) {
    cout << "-------------Available scooters IDs----------------------" << endl;
    cout<<F.getCount()<<" Scooters:";
    F.Print();
    cout<<endl;
}

void UI::printMaint_Scooters(LinkedQueue<Scooters*>& M) {
    cout << "-------------In-maintainance scooters IDs----------------------" << endl;
    cout<<M.getCount()<<" Scooters:";
    M.Print();
    cout<<endl;
}

void UI::printBack_Scooters(priQueue<Scooters*>& B) {
    cout << "-------------Scooters Back to Restaurant IDs----------------------" << endl;
    cout<<B.getCount()<<" Scooters:";
    B.Print();
    cout<<endl;
}

void UI::printCancelled_orders(LinkedQueue<Orders*>& CO) {
    cout << "------------ Cancelled Orders IDs ----------------------" << endl;
    cout<<CO.getCount()<<" Cancelled:";
    CO.Print();
    cout<<endl;
}

void UI::printFinished_orders(LinkedQueue<Orders*>& FO) {
   cout << "------------- Finished orders IDs----------------------------" << endl;
   cout<<FO.getCount()<<" Orders:";
   FO.Print();
   cout<<endl;
}

void UI::printAvalibale_ChefsID(LinkedQueue<Chefs *> &CS, LinkedQueue<Chefs *> &CN)
{
 cout << "------------- Available chefs IDs----------------------------" << endl;
 cout << CS.getCount()<<" CS: [";
 CS.Print();
 cout<<"]"<<endl;
 cout << CN.getCount()<<" CN: [";
 CN.Print();
 cout<<"]"<<endl;

}




