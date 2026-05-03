#include "Scooters.h"



int Scooters::getID() const{return ID;}

bool Scooters::Need_Maint(){return Main_Ord <= countout;}
	
int Scooters::Totaldistance(){return distanceCut;}

void Scooters::AfterMaint(){countout = 0;   distanceCut = 0;}

void Scooters::Return( int distance){distanceCut += distance*2 ;    countout++;}

int Scooters::getSpeed(){return Speed;}

int Scooters::getMain_Ord(){return Main_Ord;}

int Scooters::getMaint_Dur() { return Main_Dur;}

int Scooters::getCountout() {return countout;}

int Scooters::getfailtime() { return failtime; }

int Scooters::getfaildistance() { return faildistance; }

bool Scooters::getItWillFail() { return ItwillFail; }

void Scooters::setMaintEndTime(int time) { MaintEndTime = time; }

void Scooters::setItWillFail(bool willFail) { ItwillFail = willFail; }

void Scooters::setfailtime(int time) { failtime = time; }

void Scooters::setfaildistance(int distance) { faildistance = distance; }

int Scooters::getMaintEndTime() { return MaintEndTime; }
		
void Scooters::print(ostream& out) const {out << ID;}
    
	