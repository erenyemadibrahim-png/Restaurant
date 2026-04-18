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
public:
	
	Scooters(int id, float speed, int mainOrd, float mainDur)
    : ID(id), Speed(speed), Main_Ord(mainOrd), Main_Dur(mainDur),
      count(0), distanceCut(0)
{}

	~Scooters(){}

	int getID() const{return ID;}

	bool Need_Maint()
	{
		return Main_Ord <= count;
	}
	int Totaldistance()
	{
		return distanceCut;
	}
	void AfterMaint()
	{
		count = 0;
		distanceCut = 0;
	}
	void Return( int distance)
	{
		distanceCut += distance*2 ;
		count++;
	}

	int getSpeed()
	{
		return Speed;
	}
	int getMain_Ord()
	{
		return Main_Ord;
	}
	int getCount() {
		return count;
	}
	void print(ostream& out) const {
    out << ID;
	}
};
inline ostream& operator<<(ostream& out, Scooters* s) {
    s->print(out);
    return out;
}