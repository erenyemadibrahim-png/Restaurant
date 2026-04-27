#pragma once
#include <iostream>
using namespace std;
class Scooters
{
private:
	int ID;
	int Speed;
	int Main_Ord;
	int Main_Dur;
	int count;
	int distanceCut;
	int MaintEndTime;
public:
	
	Scooters(int id, int speed, int mainOrd, int mainDur)
    : ID(id), Speed(speed), Main_Ord(mainOrd), Main_Dur(mainDur),
      count(0), distanceCut(0){}
	~Scooters(){}

	int getID() const;
	bool Need_Maint();
	int Totaldistance();
	void AfterMaint();
	void Return( int distance);
	int getSpeed();
	int getMain_Ord();
	int getCount();
	int getMaint_Dur();
	void setMaintEndTime(int time);
	int getMaintEndTime(); 
	void print(ostream& out) const ;
};
inline ostream& operator<<(ostream& out, Scooters* s) {
    s->print(out);
    return out;
}