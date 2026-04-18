#include "Pend_OVC.h"
#include <iostream>
using namespace std;

bool Pend_OVC::CancelOrder(int id, Orders*& found) {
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

Pend_OVC::Pend_OVC()
{
}

Pend_OVC::~Pend_OVC()
{
}

void Pend_OVC::Print() const {
    cout << getCount() << " OVC: ";
    if (!frontPtr) { cout << "empty" << endl; return; }
    Node<Orders*>* curr = frontPtr;
    while (curr) {
        cout << curr->getItem()->getID();  // just ID per spec
        if (curr->getNext()) cout << ", ";
        curr = curr->getNext();
    }
    cout << endl;
}

int Pend_OVC::getCount() const{
    return count;
}
