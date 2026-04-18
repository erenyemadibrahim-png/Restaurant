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

void UI::printPending(Pend_OVC& p, LinkedQueue<Orders*>& p_OT,Pend_OVC p_OVC, LinkedQueue<Orders*>& p_OVN , priQueue<Orders*> P_OVG,LinkedQueue<Orders*>P_ODG,LinkedQueue<Orders*>P_ODN) {
    cout << "------------- Pending Orders IDs ---------------------" << endl;
    p.Print();
    cout << p_OT.getCount()<<"pending OT: [";
    p_OT.Print();
    cout<<"]"<<endl;
    p_OVC.Print();
    cout << p_OVN.getCount()<<"pending OVN: [";
    p_OVN.Print();
    cout<<"]"<<endl;
    cout << P_OVG.getCount()<<"pending OVG: [";
    P_OVG.Print();
    cout<<"]"<<endl;
    cout << P_ODG.getCount()<<"pending OVG: [";
    P_ODG.Print();
    cout<<"]"<<endl;
    cout << P_ODN.getCount()<<"pending OVG: [";
    P_ODN.Print();
    cout<<"]"<<endl;
    
}

void UI::printCookOrds(Cook_Ords& c) {
    cout << "------------- Cooking orders [Orders ID, chef ID] ---------------------" << endl;
    c.Print();
    cout<<endl;
}

void UI::printReady(RDY_OV &R_OV, LinkedQueue<Orders *> &R_OD, LinkedQueue<Orders *> &R_OT)
{
    R_OV.Print();
    cout<<R_OD.getCount()<<"Ready OD:";
    R_OD.Print();
    cout<<endl<<R_OT.getCount()<<"Ready OD:";
    R_OT.Print();
    cout<<endl;

}

void UI::printFreeTables(Fit_Tables& t) {
    cout << "------------- Available tables [ID, capacity, free seats] ----------------------" << endl;
    t.Print();
    cout<<endl;
}

void UI::printInserviseOrds(priQueue<Orders *> &InServ_Ords)
{
    cout<<"—------------- In-Service orders [order ID, scooter/Table ID] --—---------------------"<<endl;
    cout<<InServ_Ords.getCount()<<"Orders: ";
    InServ_Ords.Print();
    cout<<endl;
}


void UI::printFree_Scooters(priQueue<Scooters*>&F) {
    cout << "-------------Available scooters IDs----------------------" << endl;
    cout<<F.getCount()<<"Scooters:";
    F.Print();
    cout<<endl;
}

void UI::printMaint_Scooters(LinkedQueue<Scooters*>& M) {
    cout << "-------------In-maintainance scooters IDs----------------------" << endl;
    cout<<M.getCount()<<"Scooters:";
    M.Print();
    cout<<endl;
}

void UI::printBack_Scooters(priQueue<Scooters*>& B) {
    cout << "-------------Scooters Back to Restaurant IDs----------------------" << endl;
    cout<<B.getCount()<<"Scooters:";
    B.Print();
    cout<<endl;
}

void UI::printCancelled_orders(LinkedQueue<Orders*>& CO) {
    cout << "------------ Cancelled Orders IDs ----------------------" << endl;
    cout<<CO.getCount()<<"Orders:";
    CO.Print();
    cout<<endl;
}

void UI::printFinished_orders(LinkedQueue<Orders*>& FO) {
   cout << "------------- Finished orders IDs----------------------------" << endl;
   cout<<FO.getCount()<<"Orders:";
   FO.Print();
   cout<<endl;
}

void UI::printAvalibale_ChefsID(LinkedQueue<Chefs *> &CS, LinkedQueue<Chefs *> &CN)
{
 cout << "------------- Available chefs IDs----------------------------" << endl;
 cout << CS.getCount()<<"CS: [";
 CS.Print();
 cout<<"]"<<endl;
 cout << CN.getCount()<<"CN: [";
 CN.Print();
 cout<<"]"<<endl;

}
