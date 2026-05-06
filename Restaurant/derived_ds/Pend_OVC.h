#pragma once 
#include "../Chefs.h"
#include "../Scooters.h"
#include "../Tables.h"
#include "../Defs.h"
#include "../Orders.h"
#include "Node.h"
#include "LinkedQueue.h"

class Pend_OVC : public LinkedQueue<Orders*> {
public:
    Pend_OVC() {}
    ~Pend_OVC() {}

    bool CancelOrder(int id, Orders*& found) {
        Node<Orders*>* curr = frontPtr;
        Node<Orders*>* prev = nullptr;
        while (curr) {
            if (curr->getItem()->getID() == id) {
                found = curr->getItem();
                if (prev == nullptr) frontPtr = curr->getNext();
                else prev->setNext(curr->getNext());
                if (curr->getNext() == nullptr) backPtr = prev;
                delete curr;
                count--;
                return true;
            }
            prev = curr;
            curr = curr->getNext();
        }
        return false;
    }

    void Print_OVC() const {
        if (!frontPtr) { cout << "empty" << endl; return; }
        Node<Orders*>* curr = frontPtr;
        while (curr) {
            cout << curr->getItem()->getID();
            if (curr->getNext()) cout << ", ";
            curr = curr->getNext();
        }
    }

    int getCount() const {
        return count;
    }
};