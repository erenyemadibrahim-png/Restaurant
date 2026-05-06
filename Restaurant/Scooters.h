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
	int countout;
	int distanceCut;
	int faildistance;
	int failtime;
	bool ItwillFail;
	int MaintEndTime;
	bool isRescue;
public:
	
	Scooters(int id, int speed, int mainOrd, int mainDur)
    : ID(id), Speed(speed), Main_Ord(mainOrd), Main_Dur(mainDur),
      countout(0), distanceCut(0), isRescue(false){}
	~Scooters(){}

	int getID() const;
	bool Need_Maint();
	int Totaldistance();
	void AfterMaint();
	void Return( int distance);
	int getSpeed();
	int getMain_Ord();
	int getCountout();
	int getMaint_Dur();
	int getfailtime();
	int getfaildistance();
	bool getItWillFail();
	void setItWillFail(bool willFail);
	void setfailtime(int time);
	void setfaildistance(int distance);
	void setMaintEndTime(int time);
	int getMaintEndTime(); 
	bool getIsRescue() const { return isRescue; }
	void setIsRescue(bool val) { isRescue = val; }
	void print(ostream& out) const ;
};
inline ostream& operator<<(ostream& out, Scooters* s) {
    s->print(out);
    return out;
}