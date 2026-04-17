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

void UI::printPending(Pend_OVC& p, LinkedQueue<Orders*>& p_OT, LinkedQueue<Orders*>& p_OVN) {
    cout << "------------- Pending Orders IDs ---------------------" << endl;
    p.Print();
    p_OT.PrintPend_OT();
    p_OVN.PrintPend_OVN();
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

void UI::printFree_Scooters(priQueue<Scooters*>&F) {
    cout << "-------------Available scooters IDs----------------------" << endl;
    F.PrintScooter();
}

void UI::printMaint_Scooters(LinkedQueue<Scooters*>& M) {
    cout << "-------------In-maintainance scooters IDs----------------------" << endl;
    M.Print();
}

void UI::printBack_Scooters(priQueue<Scooters*>& B) {
    cout << "-------------Scooters Back to Restaurant IDs----------------------" << endl;
    B.PrintScooter();
}

void UI::printCancelled_orders(LinkedQueue<Orders*>& CO) {
    cout << "------------ Cancelled Orders IDs ----------------------" << endl;
    CO.PrintCancelled();
}

void UI::printFinished_orders(LinkedQueue<Orders*>& FO) {
   cout << "------------- Finished orders IDs----------------------------" << endl;
    FO.PrintFinished();
}

void UI::printAvalibale_ChefsID(LinkedQueue<Chefs *> &CS, LinkedQueue<Chefs *> &CN)
{
 cout << "------------- Available chefs IDs----------------------------" << endl;
 cout << CS.getCount()<<"CS: ";
 LinkedQueue<Chefs *> tempCSlist;
 while (! CS.isEmpty()){
    Chefs *tempCS;
     CS.dequeue(tempCS);
     cout<<tempCS->getID()<<" , ";
     tempCSlist.enqueue(tempCS);
 }
 CS=tempCSlist;
 cout << endl<<CN.getCount()<<"CN: ";
 LinkedQueue<Chefs *> tempCNlist;
 while (! CN.isEmpty()){
    Chefs *tempCN;
     CN.dequeue(tempCN);
     cout<<tempCN->getID()<<" , ";
     tempCNlist.enqueue(tempCN);
 }
 CN=tempCNlist;

}
