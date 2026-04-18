#include "RDY_OV.h"
#include <iostream>
using namespace std;
bool RDY_OV::CancelOrder(int id, Orders*& found) {
    Node<Orders*>* curr = frontPtr;
    Node<Orders*>* prev = nullptr;

    while (curr) {
        if (curr->getItem()->getID() == id) {
            found = curr->getItem();  

            if (prev == nullptr)      
                frontPtr = curr->getNext();
            else
                prev->setNext(curr->getNext());

            if (curr->getNext() == nullptr)  
                backPtr = prev;

            delete curr;   
            count--;
            return true;
        }
        prev = curr;
        curr = curr->getNext();
    }
    return false;  // not found
}

void RDY_OV::Print() const {
    cout << getCount() << " Ready OV: ";
    if (!frontPtr) { cout << "empty" << endl; return; }
    Node<Orders*>* curr = frontPtr;
    while (curr) {
        cout << curr->getItem()->getID();  // just ID per spec
        if (curr->getNext()) cout << ", ";
        curr = curr->getNext();
    }
    cout << endl;
}
RDY_OV::RDY_OV(){}
RDY_OV::~RDY_OV(){}

