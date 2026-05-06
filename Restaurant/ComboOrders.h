#pragma once
#include "Orders.h"

class ComboOrder : public Orders
{
private:
    Chefs*    assignedChefs[4];
    Scooters* assignedScooters[4];
    int numChefsNeeded;
    int numScootersNeeded;
    int numChefsAssigned;
    int numScootersAssigned;
    int numChefsUsed;    
    int numScootersUsed; 

public:
    ComboOrder(int id, int sz, int pr, int Q, int dist, int nChefs, int nScooters)
        : Orders(id, COMBO, sz, pr, Q, dist),
          numChefsNeeded(nChefs), numScootersNeeded(nScooters),
          numChefsAssigned(0), numScootersAssigned(0),numChefsUsed(0), numScootersUsed(0)
    {
        for(int i = 0; i < 4; i++){
            assignedChefs[i]    = nullptr;
            assignedScooters[i] = nullptr;
        }
    }

    // Chef management
    void addChef(Chefs* c) {
        if(numChefsAssigned < 4)
            assignedChefs[numChefsAssigned++] = c;
    }
    bool allChefsAssigned() const { return numChefsAssigned >= numChefsNeeded; }
    int  getNumChefsNeeded()    const { return numChefsNeeded; }
    int  getNumChefsAssigned()  const { return numChefsAssigned; }
    Chefs** getAssignedChefs()        { return assignedChefs; }

    // Scooter management
    void addScooter(Scooters* s) {
        if(numScootersAssigned < 4)
            assignedScooters[numScootersAssigned++] = s;
    }
    bool allScootersAssigned()    const { return numScootersAssigned >= numScootersNeeded; }
    int  getNumScootersNeeded()   const { return numScootersNeeded; }
    int  getNumScootersAssigned() const { return numScootersAssigned; }
    Scooters** getAssignedScooters()    { return assignedScooters; }

    // Release all chefs back (called by releaseChef in Restaurant)
    void clearChefs() {
        for(int i = 0; i < numChefsAssigned; i++) assignedChefs[i] = nullptr;
        numChefsAssigned = 0;
    }

    // Release all scooters back (called by releaseScooter in Restaurant)
    void clearScooters() {
        for(int i = 0; i < numScootersAssigned; i++) assignedScooters[i] = nullptr;
        numScootersAssigned = 0;
    }

    // Print override for cooking list: [ID, chef1ID chef2ID ...]
    void printCooking(ostream& out) const {
        out << "[" << ID << ", ";
        for(int i = 0; i < numChefsAssigned; i++){
            if(assignedChefs[i])
                out << assignedChefs[i]->getID();
            if(i < numChefsAssigned - 1) out << "+";
        }
        out << "]";
    }

    // Print override for in-service: [ID, S1+S2]
    void printInService(ostream& out) const {
        out << "[" << ID << ", ";
        for(int i = 0; i < numScootersAssigned; i++){
            if(assignedScooters[i])
                out << "S" << assignedScooters[i]->getID();
            if(i < numScootersAssigned - 1) out << "+";
        }
        out << "] ,";
    }
    void saveCounts() {
    numChefsUsed = numChefsAssigned;
    numScootersUsed = numScootersAssigned;
    }
    int getNumChefsUsed()    const { return numChefsUsed; }
    int getNumScootersUsed() const { return numScootersUsed; }
    // Output file line — same format as base, Tserv = TF - TS
    void printToFile(ostream& out) const {
        out << TF << " " << ID << " " << TQ << " "
            << TA << " " << TR << " " << TS << " "
            << (TA - TQ) << " "
            << (TR - TA) << " "
            << (TA - TQ) + (TS - TR) << " "
            << (TR - TA) + (TA - TQ) + (TS - TR)
            << endl;
    }
};

inline ostream& operator<<(ostream& out, ComboOrder* o){
    o->printID(out);
    return out;
}