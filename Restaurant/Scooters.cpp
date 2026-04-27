#include "Scooters.h"



int Scooters::getID() const{return ID;}

bool Scooters::Need_Maint(){return Main_Ord <= count;}
	
int Scooters::Totaldistance(){return distanceCut;}

void Scooters::AfterMaint(){count = 0;   distanceCut = 0;}

void Scooters::Return( int distance){distanceCut += distance*2 ;    count++;}

int Scooters::getSpeed(){return Speed;}

int Scooters::getMain_Ord(){return Main_Ord;}

int Scooters::getMaint_Dur() { return Main_Dur;}

int Scooters::getCount() {return count;}

void Scooters::setMaintEndTime(int time) { MaintEndTime = time; }

int Scooters::getMaintEndTime() { return MaintEndTime; }
		
void Scooters::print(ostream& out) const {out << ID;}
    
	