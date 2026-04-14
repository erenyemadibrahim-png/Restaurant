#pragma once 

#include "../Chefs.h"
#include "../Scooters.h"
#include "../Tables.h"
#include "../Defs.h"
#include "../Orders.h"
#include "priNode.h"
#include "priQueue.h"
#include <iostream>
using namespace std;

class Cook_Ords : public priQueue<Orders*> {
public:
    bool CancelOrder(int id, Orders*& found) {
        priNode<Orders*>* curr = head;
        priNode<Orders*>* prev = nullptr;
        int PRI;

        while (curr) {
            if (curr->getItem(PRI)->getID() == id) {
                found = curr->getItem(PRI);

                if (!prev)
                    head = curr->getNext();
                else
                    prev->setNext(curr->getNext());

                delete curr;
                count--;
                return true;
            }
            prev = curr;
            curr = curr->getNext();
        }
        return false;
    }

    void Print() {
    int PRI;
    cout << getCount() << " cooking orders: ";
    priNode<Orders*>* curr = head;
    if (!curr) { cout << "empty" << endl; return; }
    while (curr) {
        curr->getItem(PRI)->printCooking(cout);  // ← uses correct format
        if (curr->getNext()) cout << ", ";
        curr = curr->getNext();
    }
    cout << endl;
}

    int getCount() {
        return count;
    }
};