#pragma once
#include <iostream>
using namespace std;
class Scooters
{
private:
	int ID;
	float Speed;
	int Main_Ord;
	float Main_Dur;
	int count;
	int distanceCut;
public:
	
	Scooters(int id, float speed, int mainOrd, float mainDur)
    : ID(id), Speed(speed), Main_Ord(mainOrd), Main_Dur(mainDur),
      count(0), distanceCut(0)
{}

	~Scooters(){}








	int getID() const{return ID;}



	void print(ostream& out) const {
    out << ID;
}
};
inline ostream& operator<<(ostream& out, Scooters* s) {
    s->print(out);
    return out;
}
