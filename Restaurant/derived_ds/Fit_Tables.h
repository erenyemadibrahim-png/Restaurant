#pragma once
#include "../Chefs.h"
#include "../Scooters.h"
#include "../Tables.h"
#include "../Defs.h"
#include "priQueue.h"
#include "priNode.h"
#include <iostream>
using namespace std;



class Fit_Tables : public priQueue<Tables*> {
public:
    // searches the queue for table where freeSeats >= seatsNeeded
    // among those, returns the one with MINIMUM freeSeats
    // removes it from the queue
    Tables* getBestFit(int seatsNeeded){
        priNode<Tables*>* curr=head;
        priNode<Tables*>* prev=nullptr;
        int PRI;
        while(curr){
            if(curr->getItem(PRI)->getfreeseats()>=seatsNeeded){
                Tables* result = curr->getItem(PRI);
                if(!prev){head= curr->getNext(); count--; delete curr; return result;}
                prev->setNext(curr->getNext());
                count--;
                delete curr;
                return result;
            }
            prev= curr;
            curr=curr->getNext();
        }
        return nullptr;
    }

    bool peekBestFit(Tables*&t, int seatsNeeded){
        priNode<Tables*>* curr=head;
        int PRI;
        while(curr){
            if(curr->getItem(PRI)->getfreeseats()>=seatsNeeded){
                t = curr->getItem(PRI);
                return true;
            }
            curr=curr->getNext();
        }
        return false;
    }



    Tables* removeByID(int tableID) {
    priNode<Tables*>* curr = head;
    priNode<Tables*>* prev = nullptr;
    int PRI;

    while (curr) {
        Tables* t = curr->getItem(PRI);
        if (t->getID() == tableID) {
            if (!prev)
                head = curr->getNext();
            else
                prev->setNext(curr->getNext());
            count--;
            delete curr;
            return t;
        }
        prev = curr;
        curr = curr->getNext();
    }
    return nullptr; // not found
}
    void Print() {
    int PRI;
    cout << getCount() << " tables: ";
    priNode<Tables*>* curr = head;
    if (!curr) { cout << "empty" << endl; return; }
    while (curr) {
        cout << curr->getItem(PRI);  // calls operator<< → [T7, 8, 3]
        if (curr->getNext()) cout << ", ";
        curr = curr->getNext();
    }
    cout << endl;
    }
    int getCount(){
        return count;
    }
};